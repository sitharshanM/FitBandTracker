#include "pch.h"
#include "Helpers/DataGenerator.h"
#include "Services/DatabaseService.h"
#include "Helpers/Formatters.h"
#include <random>

using namespace FitBandTracker::Models;
using namespace FitBandTracker::Services;

namespace FitBandTracker::Helpers
{
    void DataGenerator::SeedDatabase(DatabaseService& db)
    {
        std::mt19937 rng(42); // Fixed seed for reproducible data

        auto now = std::chrono::system_clock::now();

        for (int dayOffset = 30; dayOffset >= 0; dayOffset--)
        {
            auto day = now - std::chrono::hours(24 * dayOffset);
            auto time_t_day = std::chrono::system_clock::to_time_t(day);
            struct tm tm_day;
            localtime_s(&tm_day, &time_t_day);

            char dateBuf[11];
            strftime(dateBuf, sizeof(dateBuf), "%Y-%m-%d", &tm_day);
            std::string dateStr(dateBuf);

            bool isWeekend = (tm_day.tm_wday == 0 || tm_day.tm_wday == 6);

            // ── Daily Fitness ──
            DailyFitness fitness;
            fitness.date = dateStr;

            std::uniform_int_distribution<int> stepDist(isWeekend ? 3000 : 6000, isWeekend ? 10000 : 15000);
            fitness.steps = stepDist(rng);

            fitness.distance_km = fitness.steps * 0.00075;

            std::uniform_int_distribution<int> calDist(1200, 2800);
            fitness.calories = calDist(rng);

            std::uniform_int_distribution<int> activeDist(isWeekend ? 15 : 25, isWeekend ? 60 : 90);
            fitness.active_minutes = activeDist(rng);

            std::uniform_int_distribution<int> hrDist(62, 78);
            fitness.avg_heart_rate = hrDist(rng);

            db.SaveDailyFitness(fitness);

            // ── Heart Rate Readings ──
            std::uniform_int_distribution<int> numReadings(3, 5);
            int readings = numReadings(rng);
            for (int r = 0; r < readings; r++)
            {
                HeartRateReading hr;
                std::uniform_int_distribution<int> hourDist(7, 22);
                std::uniform_int_distribution<int> minDist(0, 59);
                char tsBuf[20];
                snprintf(tsBuf, sizeof(tsBuf), "%s %02d:%02d:00", dateStr.c_str(), hourDist(rng), minDist(rng));
                hr.timestamp = tsBuf;

                std::uniform_int_distribution<int> bpmDist(58, 160);
                hr.bpm = bpmDist(rng);

                if (hr.bpm < 100) hr.zone = HeartRateZone::Rest;
                else if (hr.bpm < 130) hr.zone = HeartRateZone::FatBurn;
                else if (hr.bpm < 155) hr.zone = HeartRateZone::Cardio;
                else hr.zone = HeartRateZone::Peak;

                db.SaveHeartRateReading(hr);
            }

            // ── Sleep Record ──
            SleepRecord sleep;
            sleep.date = dateStr;

            std::uniform_int_distribution<int> bedHour(22, 24);
            std::uniform_int_distribution<int> bedMin(0, 59);
            int bh = bedHour(rng);
            char bedBuf[6];
            snprintf(bedBuf, sizeof(bedBuf), "%02d:%02d", bh > 23 ? bh - 24 : bh, bedMin(rng));
            sleep.bedtime = bedBuf;

            std::uniform_int_distribution<int> wakeHour(5, 8);
            char wakeBuf[6];
            snprintf(wakeBuf, sizeof(wakeBuf), "%02d:%02d", wakeHour(rng), bedMin(rng));
            sleep.wake_time = wakeBuf;

            std::uniform_int_distribution<int> sleepDurDist(360, 540);
            sleep.total_minutes = sleepDurDist(rng);

            std::uniform_int_distribution<int> scoreDist(55, 95);
            sleep.score = scoreDist(rng);

            // Sleep stages (proportional)
            int total = sleep.total_minutes;
            int deepPct = std::uniform_int_distribution<int>(15, 25)(rng);
            int lightPct = std::uniform_int_distribution<int>(40, 55)(rng);
            int remPct = std::uniform_int_distribution<int>(18, 25)(rng);
            int awakePct = 100 - deepPct - lightPct - remPct;

            sleep.stages.push_back({ SleepStageType::Deep, total * deepPct / 100 });
            sleep.stages.push_back({ SleepStageType::Light, total * lightPct / 100 });
            sleep.stages.push_back({ SleepStageType::REM, total * remPct / 100 });
            sleep.stages.push_back({ SleepStageType::Awake, total * awakePct / 100 });

            db.SaveSleepRecord(sleep);

            // ── Workouts ──
            std::uniform_int_distribution<int> workoutChance(1, 100);
            int chance = workoutChance(rng);
            int numWorkouts = 0;
            if (chance <= 30) numWorkouts = 1;
            else if (chance <= 40) numWorkouts = 2;

            for (int w = 0; w < numWorkouts; w++)
            {
                Workout workout;
                std::uniform_int_distribution<int> typeDist(0, 5);
                workout.type = static_cast<WorkoutType>(typeDist(rng));

                std::uniform_int_distribution<int> wHour(6, 20);
                std::uniform_int_distribution<int> wMinDist(0, 59);
                char wTimeBuf[20];
                snprintf(wTimeBuf, sizeof(wTimeBuf), "%sT%02d:%02d:00", dateStr.c_str(), wHour(rng), wMinDist(rng));
                workout.start_time = wTimeBuf;

                std::uniform_int_distribution<int> durDist(15, 75);
                workout.duration_minutes = durDist(rng);

                std::uniform_int_distribution<int> wCalDist(80, 500);
                workout.calories = wCalDist(rng);

                std::uniform_int_distribution<int> wHrDist(100, 165);
                workout.avg_heart_rate = wHrDist(rng);

                workout.distance_km = (workout.type == WorkoutType::Running ||
                    workout.type == WorkoutType::Cycling ||
                    workout.type == WorkoutType::Walking)
                    ? workout.duration_minutes * 0.12 : 0.0;

                db.SaveWorkout(workout);
            }
        }

        // ── Default Goals ──
        db.SaveGoal({ GoalType::Steps, 10000, 0, false }, { 5, 12, "" });
        db.SaveGoal({ GoalType::Calories, 2000, 0, false }, { 3, 8, "" });
        db.SaveGoal({ GoalType::Distance, 5, 0, false }, { 2, 5, "" });
        db.SaveGoal({ GoalType::ActiveMinutes, 30, 0, false }, { 7, 14, "" });
        db.SaveGoal({ GoalType::Sleep, 420, 0, false }, { 4, 10, "" });

        // ── Default Achievements (seed all, unlock some) ──
        auto achievements = GetAllAchievements();
        for (const auto& a : achievements)
        {
            bool unlock = (a.id <= 3); // Unlock first 3 for demo
            db.SaveAchievement(a.id, unlock, unlock ? GetCurrentDateString() : "");
        }

        // ── Default User Profile ──
        db.SaveUserProfile(UserProfile{});

        OutputDebugStringW(L"[FitBandTracker] Sample data seeded successfully (30 days)\n");
    }
}
