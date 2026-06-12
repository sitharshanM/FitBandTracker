#pragma once
#include "pch.h"
#include "Models/FitnessData.h"
#include "Models/SleepData.h"
#include "Models/WorkoutData.h"
#include <fstream>

namespace FitBandTracker::Services
{
    class ExportService
    {
    public:
        static bool ExportFitnessToCSV(const std::vector<Models::DailyFitness>& data, const std::wstring& filePath)
        {
            std::ofstream file(filePath);
            if (!file.is_open()) return false;
            file << "Date,Steps,Calories,Distance (km),Active Minutes,Avg Heart Rate\n";
            for (const auto& d : data)
            {
                file << d.date << "," << d.steps << "," << d.calories << ","
                     << d.distance_km << "," << d.active_minutes << "," << d.avg_heart_rate << "\n";
            }
            return true;
        }

        static bool ExportSleepToCSV(const std::vector<Models::SleepRecord>& data, const std::wstring& filePath)
        {
            std::ofstream file(filePath);
            if (!file.is_open()) return false;
            file << "Date,Bedtime,Wake Time,Total Minutes,Score\n";
            for (const auto& r : data)
            {
                file << r.date << "," << r.bedtime << "," << r.wake_time << ","
                     << r.total_minutes << "," << r.score << "\n";
            }
            return true;
        }

        static bool ExportWorkoutsToCSV(const std::vector<Models::Workout>& data, const std::wstring& filePath)
        {
            std::ofstream file(filePath);
            if (!file.is_open()) return false;
            file << "Type,Start Time,Duration (min),Calories,Avg HR,Distance (km)\n";
            for (const auto& w : data)
            {
                file << Models::WorkoutTypeToString(w.type) << "," << w.start_time << ","
                     << w.duration_minutes << "," << w.calories << "," << w.avg_heart_rate
                     << "," << w.distance_km << "\n";
            }
            return true;
        }
    };
}
