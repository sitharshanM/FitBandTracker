#pragma once
#include "pch.h"
#include "Models/DataModels.h"

namespace FitBandTracker::Services
{
    class DatabaseService; // forward declaration
}

namespace FitBandTracker::Helpers
{
    using namespace FitBandTracker::Models;

    class DataGenerator
    {
    public:
        // Seeds the database with 30 days of realistic sample data.
        // Should be called once on first-run or when user requests sample data.
        static void SeedDatabase(FitBandTracker::Services::DatabaseService& db);

    private:
        // Per-day generation
        static DailyFitness GenerateDailyFitness(const std::string& date, bool isWeekend, std::mt19937& rng);
        static std::vector<HeartRateReading> GenerateHeartRateReadings(const std::string& date, int avgHR, std::mt19937& rng);
        static SleepRecord GenerateSleepRecord(const std::string& date, bool isWeekend, std::mt19937& rng);
        static std::vector<Workout> GenerateWorkouts(const std::string& date, bool isWeekend, std::mt19937& rng);

        // Seeding helpers
        static void SeedGoals(FitBandTracker::Services::DatabaseService& db);
        static void SeedAchievements(FitBandTracker::Services::DatabaseService& db, const std::vector<DailyFitness>& fitnessData);
        static void SeedUserProfile(FitBandTracker::Services::DatabaseService& db);

        // Utility
        static std::string FormatDate(int year, int month, int day);
        static std::string FormatTime(int hour, int minute);
        static int RandomInt(std::mt19937& rng, int min, int max);
        static double RandomDouble(std::mt19937& rng, double min, double max);
    };
}
