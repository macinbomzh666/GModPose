#pragma once

#include <array>
#include <string_view>

namespace GModPose
{
    // The values are part of the saved body pose's rig identifier.
    enum class BeastForm { None = 0, VampireLord = 1, Werewolf = 2, Werebear = 3 };

    inline constexpr std::array kVampireWingBones{
        std::array{"LeftWing1", "LeftWing2", "LeftWing3", "LeftWing4", "LeftWing5"},
        std::array{"RightWing1", "RightWing2", "RightWing3", "RightWing4", "RightWing5"},
    };

    constexpr bool UsesWerewolfRig(BeastForm form)
    {
        return form == BeastForm::Werewolf || form == BeastForm::Werebear;
    }

    constexpr std::string_view JawBoneName(BeastForm form)
    {
        if (form == BeastForm::VampireLord) return "NPC Jaw";
        if (UsesWerewolfRig(form)) return "NPC Jaw [Jaw]";
        return {};
    }

    constexpr std::string_view LimbBoneName(BeastForm form, std::string_view name)
    {
        if (!UsesWerewolfRig(form)) return name;
        // The full names in the vanilla NIF and HKX identify the side before
        // the brackets. Several bracketed tags are copied from the other side.
        struct Alias { std::string_view vanilla, control; };
        constexpr std::array aliases{
            Alias{"NPC L Clavicle [RClv]", "NPC L Clavicle [LClv]"},
            Alias{"NPC L UpperArm [RUar]", "NPC L UpperArm [LUar]"},
            Alias{"NPC L Forearm [RLar]", "NPC L Forearm [LLar]"},
            Alias{"NPC L Hand [RHnd]", "NPC L Hand [LHnd]"},
            Alias{"NPC R Thigh [LThg]", "NPC R Thigh [RThg]"},
            Alias{"NPC R Calf [LClf]", "NPC R Calf [RClf]"},
            Alias{"NPC R Foot [Lft ]", "NPC R Foot [Rft ]"},
            Alias{"NPC R Toe0 [LToe]", "NPC R Toe0 [RToe]"},
        };
        for (const auto& alias : aliases) if (name == alias.vanilla) return alias.control;
        return name;
    }

    constexpr bool MatchesFingerBone(BeastForm form, std::string_view name, std::string_view expected)
    {
        if (name == expected) return true;
        constexpr auto tag = std::string_view{"NPC L Finger00 ["}.size();
        return UsesWerewolfRig(form) && expected.starts_with("NPC L Finger") &&
            expected.size() == name.size() && name.size() > tag &&
            expected[tag] == 'L' && name[tag] == 'R' &&
            name.substr(0, tag) == expected.substr(0, tag) && name.substr(tag + 1) == expected.substr(tag + 1);
    }

    struct BeastRigMarkers
    {
        constexpr void Observe(std::string_view name)
        {
            werewolfJaw |= name == JawBoneName(BeastForm::Werewolf);
            werewolfLimb |= LimbBoneName(BeastForm::Werewolf, name) != name;
            vampireJaw |= name == JawBoneName(BeastForm::VampireLord);
            vampireWing |= name == kVampireWingBones[0].front() || name == kVampireWingBones[1].front();
        }

        constexpr bool Matches(BeastForm form) const
        {
            const bool wolf = werewolfJaw && werewolfLimb;
            const bool vampire = vampireJaw && vampireWing;
            if (UsesWerewolfRig(form)) return werewolfJaw && !vampire;
            if (form == BeastForm::VampireLord) return vampireJaw && !wolf;
            return !wolf && !vampire;
        }

    private:
        bool werewolfJaw{}, werewolfLimb{}, vampireJaw{}, vampireWing{};
    };
}
