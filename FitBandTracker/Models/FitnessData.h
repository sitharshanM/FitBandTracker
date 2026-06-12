#pragma once

#include <string>
#include <vector>

namespace FitBandTracker::Models
{
    enum class HeartRateZone
    {
        Rest,
        FatBurn,
        Cardio,
        Peak
    };

    struct HeartRateReading
    {
        std::string timestamp{};
        int bpm{ 0 };
        HeartRateZone zone{ HeartRateZone::Rest };
    };

    struct HourlySteps
    {
        int hour{ 0 };   // 0-23
        int count{ 0 };
    };

    struct DailyFitness
    {
        std::string date{};            // YYYY-MM-DD
        int steps{ 0 };
        int calories{ 0 };
        double distance_km{ 0.0 };
        int active_minutes{ 0 };
        int avg_heart_rate{ 0 };

        std::vector<HeartRateReading> heart_rate_readings{};
        std::vector<HourlySteps> hourly_steps{};
    };
}
