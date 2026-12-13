// SPDX-License-Identifier: MIT
#pragma once

#include "RisaMenuIntegrationAPI.h"
#include <atomic>
#include <chrono>
#include <cwchar>
#include <mutex>
#include <string>
#ifdef _WIN32
#include <filesystem>
#include <REX/W32/KERNEL32.h>
#include <SKSE/SKSE.h>
#endif

namespace PlayerMods
{
    // Keep one instance per menu for the lifetime of its plugin. Risa callbacks
    // may run outside the game update, so only the owner's update changes the UI.
    class RisaMenu
    {
        using Clock = std::chrono::steady_clock;

    public:
        enum class Request { None, Open, Close };
        explicit RisaMenu(bool (*visible)()) : isVisible(visible) {}

        bool NativeHotkey() const { return native.load(); }
        // GetMenuHotkey returns a per-mod shortcut. The launcher key which
        // closes an included menu is stored separately in Risa's settings.
        static std::string LauncherLabel(auto read, auto keyName)
        {
            const auto code = read(L"HotkeyDIK");
            if (read(L"HotkeyIsGamepad")) return "Risa (pad)";
            if (!code || code >= 256 || read(L"HotkeySelectionPending")) return "Risa";
            auto key = keyName(code);
            if (key.empty()) return "Risa";
            std::string label;
            if (read(L"HotkeyHold")) label = "Hold ";
            else if (read(L"HotkeyTripleTap")) label = "3x ";
            else if (read(L"HotkeyDoubleTap")) label = "2x ";
            if (read(L"HotkeyCtrl")) label += "Ctrl+";
            if (read(L"HotkeyShift")) label += "Shift+";
            if (read(L"HotkeyAlt")) label += "Alt+";
            return label + key;
        }

        bool Pending() const { return requested.load() != Request::None; }
        Request Take(bool canOpen)
        {
            if (!Pending()) return Request::None;
            const std::lock_guard lock(mutex);
            if (requested.load() == Request::Open) {
                // Risa can deliver the callback before releasing its input context.
                // Discard stale opens rather than opening after a pause or load.
                if (Clock::now() >= deadline) requested.store(Request::None);
                else if (!canOpen) return Request::None;
            }
            return requested.exchange(Request::None);
        }

        void SetReady(bool value)
        {
            const std::lock_guard lock(mutex);
            ready = value;
            if (!value) requested.store(Request::None);
        }

        RisaMenuIntegrationAPI::RegistrationResult Register(RisaMenuIntegrationAPI::GetInterfaceFn get,
            const char* id, const char* name, const char* hotkey)
        {
            using namespace RisaMenuIntegrationAPI;
            const auto* base = get ? get(kTypedInterfaceVersion) : nullptr;
            const auto* api = reinterpret_cast<const InterfaceV5*>(base);
            if (!api || api->interfaceVersion != kTypedInterfaceVersion || !api->RegisterMenu)
                return Registration_IncompatibleVersion;
            MenuRegistrationV1 menu;
            menu.menuId = id;
            menu.displayName = name;
            menu.nativeHotkeyLabel = hotkey;
            menu.flags = MenuFlag_IgnoreOSCursor;
            menu.context = this;
            menu.OpenMenu = [](void* context) {
                auto& owner = *static_cast<RisaMenu*>(context);
                const std::lock_guard lock(owner.mutex);
                if (!owner.ready) return false;
                owner.deadline = Clock::now() + std::chrono::milliseconds{750};
                owner.requested.store(Request::Open);
                return true;
            };
            menu.CloseMenu = [](void* context) {
                auto& owner = *static_cast<RisaMenu*>(context);
                const std::lock_guard lock(owner.mutex);
                owner.requested.store(Request::Close);
            };
            menu.IsMenuOpen = [](void* context) { return static_cast<RisaMenu*>(context)->isVisible(); };
            menu.SetHotkeyEnabled = [](void* context, bool enabled) {
                static_cast<RisaMenu*>(context)->native.store(enabled);
            };
            const auto result = api->RegisterMenu(&menu);
            if (result != Registration_Success) {
                native.store(true);
                requested.store(Request::None);
            }
            return result;
        }

#ifdef _WIN32
        // An empty label tells the caller to show its own editable binding.
        std::string LauncherKey()
        {
            if (NativeHotkey()) return {};
            const std::lock_guard lock(labelMutex);
            const auto now = Clock::now();
            if (now >= nextCheck) {
                nextCheck = now + std::chrono::seconds{2};
                static const auto ini = std::filesystem::path(REL::Module::get().filePath().data()).parent_path() /
                    L"Data/SKSE/Plugins/RisaAllInOneMenu/Settings/RisaAllInOneMenu.ini";
                std::error_code error;
                const auto modified = std::filesystem::last_write_time(ini, error);
                if (error) {
                    label = "Risa";
                    lastModified = {};
                } else if (modified != lastModified) {
                    lastModified = modified;
                    label = LauncherLabel([](const wchar_t* key) {
                        wchar_t value[24]{};
                        REX::W32::GetPrivateProfileStringW(L"General", key, L"", value, 24, ini.c_str());
                        return std::wcstoul(value, nullptr, 10);
                    }, [](unsigned code) { return SKSE::InputMap::GetKeyName(code); });
                }
            }
            return label;
        }

        void Connect(const char* id, const char* name, const char* hotkey)
        {
            using namespace RisaMenuIntegrationAPI;
            const auto module = REX::W32::GetModuleHandleW(L"RisaAllInOneMenu.dll");
            if (!module) return;
            const auto get = reinterpret_cast<GetInterfaceFn>(
                REX::W32::GetProcAddress(module, "RisaAllInOneMenu_GetIntegrationAPI"));
            const auto result = Register(get, id, name, hotkey);
            if (result == Registration_Success) SKSE::log::info("Registered {} with Risa", id);
            else SKSE::log::warn("Risa registration failed for {} ({}). Native key remains enabled.",
                id, static_cast<unsigned>(result));
        }
#endif

    private:
#ifdef _WIN32
        std::mutex labelMutex;
        Clock::time_point nextCheck{};
        std::filesystem::file_time_type lastModified{};
        std::string label{"Risa"};
#endif
        bool (*isVisible)();
        std::atomic_bool native{true};
        std::mutex mutex;
        bool ready{};
        Clock::time_point deadline{};
        std::atomic<Request> requested{Request::None};
    };
}
