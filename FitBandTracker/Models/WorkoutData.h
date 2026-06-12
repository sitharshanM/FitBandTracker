#pragma once

#include <string>
#include <vector>
#include <stdexcept>

namespace FitBandTracker::Models
{
    enum class WorkoutType
    {
        Running,
        Cycling,
        Swimming,
        Gym,
        Yoga,
        Walking
    };

    struct Workout
    {
        int id{ 0 };
        WorkoutType type{ WorkoutType::Running };
        std::string start_time{};      // YYYY-MM-DD HH:MM:SS
        int duration_minutes{ 0 };
        int calories{ 0 };
        int avg_heart_rate{ 0 };
        double distance_km{ 0.0 };
    };

    inline std::string WorkoutTypeToString(WorkoutType type)
    {
        switch (type)
        {
        case WorkoutType::Running:  return "Running";
        case WorkoutType::Cycling:  return "Cycling";
        case WorkoutType::Swimming: return "Swimming";
        case WorkoutType::Gym:      return "Gym";
        case WorkoutType::Yoga:     return "Yoga";
        case WorkoutType::Walking:  return "Walking";
        default:                    return "Unknown";
        }
    }

    inline WorkoutType StringToWorkoutType(const std::string& str)
    {
        if (str == "Running")  return WorkoutType::Running;
        if (str == "Cycling")  return WorkoutType::Cycling;
        if (str == "Swimming") return WorkoutType::Swimming;
        if (str == "Gym")      return WorkoutType::Gym;
        if (str == "Yoga")     return WorkoutType::Yoga;
        if (str == "Walking")  return WorkoutType::Walking;
        throw std::invalid_argument("Unknown workout type: " + str);
    }

    inline std::wstring WorkoutTypeToWString(WorkoutType type)
    {
        switch (type)
        {
        case WorkoutType::Running:  return L"Running";
        case WorkoutType::Cycling:  return L"Cycling";
        case WorkoutType::Swimming: return L"Swimming";
        case WorkoutType::Gym:      return L"Gym";
        case WorkoutType::Yoga:     return L"Yoga";
        case WorkoutType::Walking:  return L"Walking";
        default:                    return L"Unknown";
        }
    }

    inline std::wstring WorkoutTypeToGlyph(WorkoutType type)
    {
        switch (type)
        {
        case WorkoutType::Running:  return L"\uE805"; // Running
        case WorkoutType::Cycling:  return L"\uEB5D"; // Cycling
        case WorkoutType::Swimming: return L"\uE81E"; // Swimming
        case WorkoutType::Gym:      return L"\uE71E"; // Gym/Fitness
        case WorkoutType::Yoga:     return L"\uE9CE"; // Yoga/Meditation
        case WorkoutType::Walking:  return L"\uE726"; // Walking
        default:                    return L"\uE7FC"; // Default activity
        }
    }
}
