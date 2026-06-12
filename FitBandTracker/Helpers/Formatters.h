#pragma once

#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <cmath>
#include <ctime>

#include "Models/SleepData.h"
#include "Models/WorkoutData.h"
#include "Models/FitnessData.h"

namespace FitBandTracker::Helpers
{
    // Format an integer with comma separators: 10432 -> L"10,432"
    inline std::wstring FormatWithCommas(int value)
    {
        bool negative = value < 0;
        if (negative) value = -value;

        std::wstring digits = std::to_wstring(value);
        std::wstring result;
        int count = 0;

        for (auto it = digits.rbegin(); it != digits.rend(); ++it)
        {
            if (count > 0 && count % 3 == 0)
            {
                result.insert(result.begin(), L',');
            }
            result.insert(result.begin(), *it);
            ++count;
        }

        if (negative)
        {
            result.insert(result.begin(), L'-');
        }

        return result;
    }

    // Format distance: 2.5 -> L"2.5 km"
    inline std::wstring FormatDistance(double km)
    {
        std::wostringstream oss;
        if (km < 0.01)
        {
            oss << L"0 km";
        }
        else if (std::fmod(km, 1.0) < 0.01)
        {
            oss << static_cast<int>(km) << L" km";
        }
        else
        {
            oss << std::fixed << std::setprecision(1) << km << L" km";
        }
        return oss.str();
    }

    // Format duration in minutes: 452 -> L"7h 32m"
    inline std::wstring FormatDuration(int minutes)
    {
        if (minutes <= 0) return L"0m";

        int hours = minutes / 60;
        int mins = minutes % 60;

        std::wostringstream oss;
        if (hours > 0)
        {
            oss << hours << L"h";
            if (mins > 0)
            {
                oss << L" " << mins << L"m";
            }
        }
        else
        {
            oss << mins << L"m";
        }
        return oss.str();
    }

    // Format calories: 1234 -> L"1,234 kcal"
    inline std::wstring FormatCalories(int cal)
    {
        return FormatWithCommas(cal) + L" kcal";
    }

    // Format heart rate: 72 -> L"72 BPM"
    inline std::wstring FormatHeartRate(int bpm)
    {
        return std::to_wstring(bpm) + L" BPM";
    }

    // Format percentage: 0.75 -> L"75%"
    inline std::wstring FormatPercentage(double pct)
    {
        int rounded = static_cast<int>(std::round(pct * 100.0));
        return std::to_wstring(rounded) + L"%";
    }

    // Format sleep stage type to display string
    inline std::wstring FormatSleepStage(Models::SleepStageType stage)
    {
        switch (stage)
        {
        case Models::SleepStageType::Deep:   return L"Deep Sleep";
        case Models::SleepStageType::Light:  return L"Light Sleep";
        case Models::SleepStageType::REM:    return L"REM";
        case Models::SleepStageType::Awake:  return L"Awake";
        default:                             return L"Unknown";
        }
    }

    // Format workout type to display string
    inline std::wstring FormatWorkoutType(Models::WorkoutType type)
    {
        return Models::WorkoutTypeToWString(type);
    }

    // Get heart rate zone display name
    inline std::wstring GetHeartRateZoneName(Models::HeartRateZone zone)
    {
        switch (zone)
        {
        case Models::HeartRateZone::Rest:    return L"Rest";
        case Models::HeartRateZone::FatBurn: return L"Fat Burn";
        case Models::HeartRateZone::Cardio:  return L"Cardio";
        case Models::HeartRateZone::Peak:    return L"Peak";
        default:                             return L"Unknown";
        }
    }

    // Get heart rate zone color as hex string for UI rendering
    inline std::wstring GetHeartRateZoneColor(Models::HeartRateZone zone)
    {
        switch (zone)
        {
        case Models::HeartRateZone::Rest:    return L"#4CAF50";  // Green
        case Models::HeartRateZone::FatBurn: return L"#FFC107";  // Amber/Yellow
        case Models::HeartRateZone::Cardio:  return L"#FF9800";  // Orange
        case Models::HeartRateZone::Peak:    return L"#F44336";  // Red
        default:                             return L"#9E9E9E";  // Grey
        }
    }

    // Get current date as YYYY-MM-DD string
    inline std::string GetCurrentDateString()
    {
        auto now = std::chrono::system_clock::now();
        auto time_t_now = std::chrono::system_clock::to_time_t(now);

        struct tm local_time {};
        localtime_s(&local_time, &time_t_now);

        std::ostringstream oss;
        oss << std::put_time(&local_time, "%Y-%m-%d");
        return oss.str();
    }

    // Get current time as HH:MM:SS string
    inline std::string GetCurrentTimeString()
    {
        auto now = std::chrono::system_clock::now();
        auto time_t_now = std::chrono::system_clock::to_time_t(now);

        struct tm local_time {};
        localtime_s(&local_time, &time_t_now);

        std::ostringstream oss;
        oss << std::put_time(&local_time, "%H:%M:%S");
        return oss.str();
    }

    // Get current date and time as YYYY-MM-DD HH:MM:SS string
    inline std::string GetCurrentDateTimeString()
    {
        auto now = std::chrono::system_clock::now();
        auto time_t_now = std::chrono::system_clock::to_time_t(now);

        struct tm local_time {};
        localtime_s(&local_time, &time_t_now);

        std::ostringstream oss;
        oss << std::put_time(&local_time, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

    // Format a steps count with label: 10432 -> L"10,432 steps"
    inline std::wstring FormatSteps(int steps)
    {
        return FormatWithCommas(steps) + L" steps";
    }

    // Format active minutes: 45 -> L"45 min"
    inline std::wstring FormatActiveMinutes(int minutes)
    {
        return std::to_wstring(minutes) + L" min";
    }

    // Format sleep score: 85 -> L"85/100"
    inline std::wstring FormatSleepScore(int score)
    {
        return std::to_wstring(score) + L"/100";
    }

    // Get a color for sleep score quality
    inline std::wstring GetSleepScoreColor(int score)
    {
        if (score >= 90) return L"#4CAF50";       // Excellent - Green
        if (score >= 75) return L"#8BC34A";       // Good - Light Green
        if (score >= 60) return L"#FFC107";       // Fair - Amber
        if (score >= 40) return L"#FF9800";       // Poor - Orange
        return L"#F44336";                         // Bad - Red
    }

    // Get a color for goal progress
    inline std::wstring GetGoalProgressColor(double progress)
    {
        if (progress >= 1.0) return L"#4CAF50";   // Complete - Green
        if (progress >= 0.75) return L"#8BC34A";  // Almost - Light Green
        if (progress >= 0.50) return L"#FFC107";  // Halfway - Amber
        if (progress >= 0.25) return L"#FF9800";  // Starting - Orange
        return L"#F44336";                         // Early - Red
    }

    // Format sleep stage color for charts
    inline std::wstring GetSleepStageColor(Models::SleepStageType stage)
    {
        switch (stage)
        {
        case Models::SleepStageType::Deep:   return L"#3F51B5";  // Indigo
        case Models::SleepStageType::Light:  return L"#64B5F6";  // Light Blue
        case Models::SleepStageType::REM:    return L"#9C27B0";  // Purple
        case Models::SleepStageType::Awake:  return L"#FF5722";  // Deep Orange
        default:                             return L"#9E9E9E";  // Grey
        }
    }
}
