#pragma once

#include <string>
#include <vector>

namespace FitBandTracker::Models
{
    enum class SleepStageType
    {
        Deep,
        Light,
        REM,
        Awake
    };

    struct SleepStage
    {
        SleepStageType stage_type{ SleepStageType::Light };
        int duration_minutes{ 0 };
    };

    struct SleepRecord
    {
        int id{ 0 };
        std::string date{};            // YYYY-MM-DD
        std::string bedtime{};         // HH:MM:SS
        std::string wake_time{};       // HH:MM:SS
        int total_minutes{ 0 };
        int score{ 0 };                // 0-100
        std::vector<SleepStage> stages{};
    };
}
