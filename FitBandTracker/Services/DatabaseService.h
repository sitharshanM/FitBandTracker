#pragma once
#include "pch.h"
#include "Models/FitnessData.h"
#include "Models/SleepData.h"
#include "Models/WorkoutData.h"
#include "Models/GoalData.h"
#include "Models/UserProfile.h"
#include <filesystem>
#include <optional>

namespace FitBandTracker::Services
{
    class DatabaseService
    {
    public:
        static DatabaseService& GetInstance();

        void Initialize();
        void Close();

        // Daily Fitness
        void SaveDailyFitness(const Models::DailyFitness& data);
        std::optional<Models::DailyFitness> GetDailyFitness(const std::string& date);
        std::vector<Models::DailyFitness> GetFitnessRange(const std::string& startDate, const std::string& endDate);

        // Heart Rate
        void SaveHeartRateReading(const Models::HeartRateReading& reading);
        std::vector<Models::HeartRateReading> GetRecentHeartRateReadings(int count);

        // Sleep
        void SaveSleepRecord(const Models::SleepRecord& record);
        std::optional<Models::SleepRecord> GetLatestSleepRecord();
        std::vector<Models::SleepRecord> GetSleepRange(const std::string& startDate, const std::string& endDate);

        // Workouts
        void SaveWorkout(const Models::Workout& workout);
        std::vector<Models::Workout> GetWorkouts(const std::string& date);
        std::vector<Models::Workout> GetWorkoutRange(const std::string& startDate, const std::string& endDate);

        // Goals
        void SaveGoal(const Models::Goal& goal, const Models::Streak& streak);
        std::vector<std::pair<Models::Goal, Models::Streak>> GetGoals();

        // Achievements
        void SaveAchievement(int id, bool unlocked, const std::string& date);
        std::vector<Models::Achievement> GetAchievements();

        // User Profile
        void SaveUserProfile(const Models::UserProfile& profile);
        Models::UserProfile GetUserProfile();

        // Data management
        void ClearAllData();

    private:
        DatabaseService() = default;
        ~DatabaseService();

        DatabaseService(const DatabaseService&) = delete;
        DatabaseService& operator=(const DatabaseService&) = delete;

        void CreateTables();
        void ExecuteSQL(const std::string& sql);
        std::string GetDatabasePath();

        sqlite3* m_db = nullptr;
        bool m_initialized = false;
    };
}
