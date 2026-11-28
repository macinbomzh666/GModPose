#pragma once

#include <REX/W32/KERNEL32.h>
#include <cstdint>

namespace PlayerHubAPI
{
    // PlayerHub 3.2.0 publishes this two-slot Windows ABI as interface version 1.
    using PoseWindowHold = std::uint32_t;

    class IVPlayerHub1
    {
    public:
        [[nodiscard]] virtual PoseWindowHold OpenPoseWindow(const char* owner) noexcept = 0;
        virtual void ClosePoseWindow(PoseWindowHold hold) noexcept = 0;

    protected:
        ~IVPlayerHub1() = default;
    };

    [[nodiscard]] inline IVPlayerHub1* Get() noexcept
    {
        using Request = void* (*)(std::uint32_t);
        static auto* const api = []() -> IVPlayerHub1* {
            const auto module = REX::W32::GetModuleHandleW(L"PlayerHub.dll");
            if (!module) return nullptr;
            const auto request = reinterpret_cast<Request>(REX::W32::GetProcAddress(module, "RequestPluginAPI"));
            return request ? static_cast<IVPlayerHub1*>(request(1)) : nullptr;
        }();
        return api;
    }
}
