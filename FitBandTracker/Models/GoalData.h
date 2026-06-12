#pragma once

#include <string>
#include <vector>

namespace FitBandTracker::Models
{
    enum class GoalType
    {
        Steps,
        Calories,
        Distance,
        ActiveMinutes,
        Sleep
    };

    struct Goal
    {
        GoalType type{ GoalType::Steps };
        int target{ 0 };
        int current{ 0 };
        bool is_achieved{ false };

        double GetProgress() const
        {
            if (target <= 0) return 0.0;
            double progress = static_cast<double>(current) / static_cast<double>(target);
            return (progress > 1.0) ? 1.0 : progress;
        }
    };

    struct Streak
    {
        int current_days{ 0 };
        int longest_days{ 0 };
        std::string last_date{};       // YYYY-MM-DD
    };

    struct Achievement
    {
        int id{ 0 };
        std::string name{};
        std::string description{};
        std::wstring icon_glyph{};     // Segoe MDL2 Assets glyph
        bool is_unlocked{ false };
        std::string unlock_date{};     // YYYY-MM-DD or empty
    };

    inline std::vector<Achievement> GetAllAchievements()
    {
        return {
            Achievement{
                1,
                "First Steps",
                "Walk 1,000 steps in a single day",
                L"\uE805",    // Walking icon
                false,
                ""
            },
            Achievement{
                2,
                "Marathon",
                "Walk 10,000 steps in a single day",
                L"\uE7C1",    // Trophy icon
                false,
                ""
            },
            Achievement{
                3,
                "5K Runner",
                "Complete a 5 km run in a single workout",
                L"\uEA69",    // Runner icon
                false,
                ""
            },
            Achievement{
                4,
                "Early Bird",
                "Go to sleep before 11:00 PM for 3 consecutive days",
                L"\uEC46",    // Sunrise/morning icon
                false,
                ""
            },
            Achievement{
                5,
                "Night Owl",
                "Log activity after 10:00 PM",
                L"\uE708",    // Moon/night icon
                false,
                ""
            },
            Achievement{
                6,
                "Streak Master",
                "Maintain a 7-day activity streak",
                L"\uE734",    // Flame/fire icon
                false,
                ""
            },
            Achievement{
                7,
                "Calorie Crusher",
                "Burn 500 or more calories in a single day",
                L"\uECAD",    // Lightning bolt icon
                false,
                ""
            },
            Achievement{
                8,
                "Heart Champion",
                "Spend 30 minutes in the cardio heart rate zone",
                L"\uEB51",    // Heart icon
                false,
                ""
            },
            Achievement{
                9,
                "Sleep Expert",
                "Achieve a sleep score above 90",
                L"\uE81C",    // Star/excellent icon
                false,
                ""
            },
            Achievement{
                10,
                "Iron Will",
                "Maintain a 30-day activity streak",
                L"\uE735",    // Shield/strength icon
                false,
                ""
            }
        };
    }

    inline std::wstring GoalTypeToWString(GoalType type)
    {
        switch (type)
        {
        case GoalType::Steps:          return L"Steps";
        case GoalType::Calories:       return L"Calories";
        case GoalType::Distance:       return L"Distance";
        case GoalType::ActiveMinutes:  return L"Active Minutes";
        case GoalType::Sleep:          return L"Sleep";
        default:                       return L"Unknown";
        }
    }

    inline std::wstring GoalTypeToGlyph(GoalType type)
    {
        switch (type)
        {
        case GoalType::Steps:          return L"\uE805";
        case GoalType::Calories:       return L"\uECAD";
        case GoalType::Distance:       return L"\uE707";
        case GoalType::ActiveMinutes:  return L"\uE916";
        case GoalType::Sleep:          return L"\uE708";
        default:                       return L"\uE7FC";
        }
    }
}
