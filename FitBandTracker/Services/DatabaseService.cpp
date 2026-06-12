#include "pch.h"
#include "Services/DatabaseService.h"
#include <ShlObj.h>

using namespace FitBandTracker::Models;

namespace FitBandTracker::Services
{
    DatabaseService& DatabaseService::GetInstance()
    {
        static DatabaseService instance;
        return instance;
    }

    DatabaseService::~DatabaseService()
    {
        Close();
    }

    std::string DatabaseService::GetDatabasePath()
    {
        wchar_t* appDataPath = nullptr;
        SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &appDataPath);
        std::wstring basePath(appDataPath);
        CoTaskMemFree(appDataPath);

        std::wstring dbDir = basePath + L"\\FitBandTracker";
        std::filesystem::create_directories(dbDir);

        // Convert wide to narrow for sqlite3_open
        std::wstring dbPath = dbDir + L"\\fitband.db";
        int size = WideCharToMultiByte(CP_UTF8, 0, dbPath.c_str(), -1, nullptr, 0, nullptr, nullptr);
        std::string narrowPath(size - 1, '\0');
        WideCharToMultiByte(CP_UTF8, 0, dbPath.c_str(), -1, narrowPath.data(), size, nullptr, nullptr);
        return narrowPath;
    }

    void DatabaseService::Initialize()
    {
        if (m_initialized) return;

        std::string dbPath = GetDatabasePath();
        int rc = sqlite3_open(dbPath.c_str(), &m_db);
        if (rc != SQLITE_OK)
        {
            OutputDebugStringW(L"[FitBandTracker] Failed to open database\n");
            return;
        }

        ExecuteSQL("PRAGMA journal_mode=WAL;");
        ExecuteSQL("PRAGMA foreign_keys=ON;");
        CreateTables();
        m_initialized = true;
        OutputDebugStringW(L"[FitBandTracker] Database initialized successfully\n");
    }

    void DatabaseService::Close()
    {
        if (m_db)
        {
            sqlite3_close(m_db);
            m_db = nullptr;
            m_initialized = false;
        }
    }

    void DatabaseService::ExecuteSQL(const std::string& sql)
    {
        char* errMsg = nullptr;
        int rc = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
        if (rc != SQLITE_OK)
        {
            std::string err = errMsg ? errMsg : "Unknown error";
            sqlite3_free(errMsg);
            OutputDebugStringA(("[FitBandTracker] SQL Error: " + err + "\n").c_str());
        }
    }

    void DatabaseService::CreateTables()
    {
        ExecuteSQL(R"(
            CREATE TABLE IF NOT EXISTS daily_fitness (
                date TEXT PRIMARY KEY,
                steps INTEGER DEFAULT 0,
                calories INTEGER DEFAULT 0,
                distance_km REAL DEFAULT 0.0,
                active_minutes INTEGER DEFAULT 0,
                avg_heart_rate INTEGER DEFAULT 0
            );
        )");

        ExecuteSQL(R"(
            CREATE TABLE IF NOT EXISTS heart_rate_readings (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                timestamp TEXT NOT NULL,
                bpm INTEGER NOT NULL,
                zone TEXT NOT NULL
            );
        )");

        ExecuteSQL(R"(
            CREATE TABLE IF NOT EXISTS sleep_records (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                date TEXT NOT NULL,
                bedtime TEXT,
                wake_time TEXT,
                total_minutes INTEGER DEFAULT 0,
                score INTEGER DEFAULT 0
            );
        )");

        ExecuteSQL(R"(
            CREATE TABLE IF NOT EXISTS sleep_stages (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                record_id INTEGER NOT NULL,
                stage_type TEXT NOT NULL,
                duration_minutes INTEGER DEFAULT 0,
                FOREIGN KEY(record_id) REFERENCES sleep_records(id)
            );
        )");

        ExecuteSQL(R"(
            CREATE TABLE IF NOT EXISTS workouts (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                type TEXT NOT NULL,
                start_time TEXT NOT NULL,
                duration_minutes INTEGER DEFAULT 0,
                calories INTEGER DEFAULT 0,
                avg_heart_rate INTEGER DEFAULT 0,
                distance_km REAL DEFAULT 0.0
            );
        )");

        ExecuteSQL(R"(
            CREATE TABLE IF NOT EXISTS goals (
                type TEXT PRIMARY KEY,
                target INTEGER DEFAULT 0,
                current_streak INTEGER DEFAULT 0,
                longest_streak INTEGER DEFAULT 0,
                last_date TEXT
            );
        )");

        ExecuteSQL(R"(
            CREATE TABLE IF NOT EXISTS achievements (
                id INTEGER PRIMARY KEY,
                name TEXT NOT NULL,
                is_unlocked INTEGER DEFAULT 0,
                unlock_date TEXT
            );
        )");

        ExecuteSQL(R"(
            CREATE TABLE IF NOT EXISTS user_profile (
                id INTEGER PRIMARY KEY DEFAULT 1,
                name TEXT DEFAULT 'User',
                age INTEGER DEFAULT 25,
                weight_kg REAL DEFAULT 70.0,
                height_cm REAL DEFAULT 170.0,
                gender TEXT DEFAULT 'Male',
                resting_hr INTEGER DEFAULT 70
            );
        )");
    }

    // ═══════════════ Daily Fitness ═══════════════

    void DatabaseService::SaveDailyFitness(const DailyFitness& data)
    {
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "INSERT OR REPLACE INTO daily_fitness (date, steps, calories, distance_km, active_minutes, avg_heart_rate) VALUES (?, ?, ?, ?, ?, ?)";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, data.date.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 2, data.steps);
            sqlite3_bind_int(stmt, 3, data.calories);
            sqlite3_bind_double(stmt, 4, data.distance_km);
            sqlite3_bind_int(stmt, 5, data.active_minutes);
            sqlite3_bind_int(stmt, 6, data.avg_heart_rate);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }

    std::optional<DailyFitness> DatabaseService::GetDailyFitness(const std::string& date)
    {
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "SELECT date, steps, calories, distance_km, active_minutes, avg_heart_rate FROM daily_fitness WHERE date = ?";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, date.c_str(), -1, SQLITE_TRANSIENT);
            if (sqlite3_step(stmt) == SQLITE_ROW)
            {
                DailyFitness d;
                d.date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                d.steps = sqlite3_column_int(stmt, 1);
                d.calories = sqlite3_column_int(stmt, 2);
                d.distance_km = sqlite3_column_double(stmt, 3);
                d.active_minutes = sqlite3_column_int(stmt, 4);
                d.avg_heart_rate = sqlite3_column_int(stmt, 5);
                sqlite3_finalize(stmt);
                return d;
            }
            sqlite3_finalize(stmt);
        }
        return std::nullopt;
    }

    std::vector<DailyFitness> DatabaseService::GetFitnessRange(const std::string& startDate, const std::string& endDate)
    {
        std::vector<DailyFitness> results;
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "SELECT date, steps, calories, distance_km, active_minutes, avg_heart_rate FROM daily_fitness WHERE date >= ? AND date <= ? ORDER BY date";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, startDate.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, endDate.c_str(), -1, SQLITE_TRANSIENT);
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                DailyFitness d;
                d.date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                d.steps = sqlite3_column_int(stmt, 1);
                d.calories = sqlite3_column_int(stmt, 2);
                d.distance_km = sqlite3_column_double(stmt, 3);
                d.active_minutes = sqlite3_column_int(stmt, 4);
                d.avg_heart_rate = sqlite3_column_int(stmt, 5);
                results.push_back(d);
            }
            sqlite3_finalize(stmt);
        }
        return results;
    }

    // ═══════════════ Heart Rate ═══════════════

    void DatabaseService::SaveHeartRateReading(const HeartRateReading& reading)
    {
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "INSERT INTO heart_rate_readings (timestamp, bpm, zone) VALUES (?, ?, ?)";

        std::string zoneName;
        switch (reading.zone)
        {
        case HeartRateZone::Rest: zoneName = "Rest"; break;
        case HeartRateZone::FatBurn: zoneName = "FatBurn"; break;
        case HeartRateZone::Cardio: zoneName = "Cardio"; break;
        case HeartRateZone::Peak: zoneName = "Peak"; break;
        }

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, reading.timestamp.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 2, reading.bpm);
            sqlite3_bind_text(stmt, 3, zoneName.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }

    std::vector<HeartRateReading> DatabaseService::GetRecentHeartRateReadings(int count)
    {
        std::vector<HeartRateReading> results;
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "SELECT timestamp, bpm, zone FROM heart_rate_readings ORDER BY timestamp DESC LIMIT ?";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_int(stmt, 1, count);
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                HeartRateReading r;
                r.timestamp = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                r.bpm = sqlite3_column_int(stmt, 1);
                std::string zone = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
                if (zone == "FatBurn") r.zone = HeartRateZone::FatBurn;
                else if (zone == "Cardio") r.zone = HeartRateZone::Cardio;
                else if (zone == "Peak") r.zone = HeartRateZone::Peak;
                else r.zone = HeartRateZone::Rest;
                results.push_back(r);
            }
            sqlite3_finalize(stmt);
        }
        return results;
    }

    // ═══════════════ Sleep ═══════════════

    void DatabaseService::SaveSleepRecord(const SleepRecord& record)
    {
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "INSERT INTO sleep_records (date, bedtime, wake_time, total_minutes, score) VALUES (?, ?, ?, ?, ?)";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, record.date.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, record.bedtime.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 3, record.wake_time.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 4, record.total_minutes);
            sqlite3_bind_int(stmt, 5, record.score);
            sqlite3_step(stmt);

            int64_t recordId = sqlite3_last_insert_rowid(m_db);
            sqlite3_finalize(stmt);

            // Save stages
            for (const auto& stage : record.stages)
            {
                const char* stageSql = "INSERT INTO sleep_stages (record_id, stage_type, duration_minutes) VALUES (?, ?, ?)";
                if (sqlite3_prepare_v2(m_db, stageSql, -1, &stmt, nullptr) == SQLITE_OK)
                {
                    sqlite3_bind_int64(stmt, 1, recordId);
                    std::string stageType;
                    switch (stage.stage_type)
                    {
                    case SleepStageType::Deep: stageType = "Deep"; break;
                    case SleepStageType::Light: stageType = "Light"; break;
                    case SleepStageType::REM: stageType = "REM"; break;
                    case SleepStageType::Awake: stageType = "Awake"; break;
                    }
                    sqlite3_bind_text(stmt, 2, stageType.c_str(), -1, SQLITE_TRANSIENT);
                    sqlite3_bind_int(stmt, 3, stage.duration_minutes);
                    sqlite3_step(stmt);
                    sqlite3_finalize(stmt);
                }
            }
        }
    }

    std::optional<SleepRecord> DatabaseService::GetLatestSleepRecord()
    {
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "SELECT id, date, bedtime, wake_time, total_minutes, score FROM sleep_records ORDER BY date DESC LIMIT 1";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            if (sqlite3_step(stmt) == SQLITE_ROW)
            {
                SleepRecord r;
                r.id = sqlite3_column_int(stmt, 0);
                r.date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
                r.bedtime = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
                r.wake_time = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
                r.total_minutes = sqlite3_column_int(stmt, 4);
                r.score = sqlite3_column_int(stmt, 5);
                sqlite3_finalize(stmt);

                // Load stages
                const char* stagesSql = "SELECT stage_type, duration_minutes FROM sleep_stages WHERE record_id = ?";
                if (sqlite3_prepare_v2(m_db, stagesSql, -1, &stmt, nullptr) == SQLITE_OK)
                {
                    sqlite3_bind_int(stmt, 1, r.id);
                    while (sqlite3_step(stmt) == SQLITE_ROW)
                    {
                        SleepStage s;
                        std::string type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                        if (type == "Deep") s.stage_type = SleepStageType::Deep;
                        else if (type == "Light") s.stage_type = SleepStageType::Light;
                        else if (type == "REM") s.stage_type = SleepStageType::REM;
                        else s.stage_type = SleepStageType::Awake;
                        s.duration_minutes = sqlite3_column_int(stmt, 1);
                        r.stages.push_back(s);
                    }
                    sqlite3_finalize(stmt);
                }
                return r;
            }
            sqlite3_finalize(stmt);
        }
        return std::nullopt;
    }

    std::vector<SleepRecord> DatabaseService::GetSleepRange(const std::string& startDate, const std::string& endDate)
    {
        std::vector<SleepRecord> results;
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "SELECT id, date, bedtime, wake_time, total_minutes, score FROM sleep_records WHERE date >= ? AND date <= ? ORDER BY date";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, startDate.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, endDate.c_str(), -1, SQLITE_TRANSIENT);
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                SleepRecord r;
                r.id = sqlite3_column_int(stmt, 0);
                r.date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
                r.bedtime = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
                r.wake_time = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
                r.total_minutes = sqlite3_column_int(stmt, 4);
                r.score = sqlite3_column_int(stmt, 5);
                results.push_back(r);
            }
            sqlite3_finalize(stmt);
        }
        return results;
    }

    // ═══════════════ Workouts ═══════════════

    void DatabaseService::SaveWorkout(const Workout& workout)
    {
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "INSERT INTO workouts (type, start_time, duration_minutes, calories, avg_heart_rate, distance_km) VALUES (?, ?, ?, ?, ?, ?)";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            std::string type = WorkoutTypeToString(workout.type);
            sqlite3_bind_text(stmt, 1, type.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, workout.start_time.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 3, workout.duration_minutes);
            sqlite3_bind_int(stmt, 4, workout.calories);
            sqlite3_bind_int(stmt, 5, workout.avg_heart_rate);
            sqlite3_bind_double(stmt, 6, workout.distance_km);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }

    std::vector<Workout> DatabaseService::GetWorkouts(const std::string& date)
    {
        std::vector<Workout> results;
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "SELECT id, type, start_time, duration_minutes, calories, avg_heart_rate, distance_km FROM workouts WHERE start_time LIKE ? ORDER BY start_time DESC";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            std::string pattern = date + "%";
            sqlite3_bind_text(stmt, 1, pattern.c_str(), -1, SQLITE_TRANSIENT);
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                Workout w;
                w.id = sqlite3_column_int(stmt, 0);
                w.type = StringToWorkoutType(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
                w.start_time = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
                w.duration_minutes = sqlite3_column_int(stmt, 3);
                w.calories = sqlite3_column_int(stmt, 4);
                w.avg_heart_rate = sqlite3_column_int(stmt, 5);
                w.distance_km = sqlite3_column_double(stmt, 6);
                results.push_back(w);
            }
            sqlite3_finalize(stmt);
        }
        return results;
    }

    std::vector<Workout> DatabaseService::GetWorkoutRange(const std::string& startDate, const std::string& endDate)
    {
        std::vector<Workout> results;
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "SELECT id, type, start_time, duration_minutes, calories, avg_heart_rate, distance_km FROM workouts WHERE start_time >= ? AND start_time <= ? ORDER BY start_time";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, startDate.c_str(), -1, SQLITE_TRANSIENT);
            std::string endRange = endDate + "T23:59:59";
            sqlite3_bind_text(stmt, 2, endRange.c_str(), -1, SQLITE_TRANSIENT);
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                Workout w;
                w.id = sqlite3_column_int(stmt, 0);
                w.type = StringToWorkoutType(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
                w.start_time = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
                w.duration_minutes = sqlite3_column_int(stmt, 3);
                w.calories = sqlite3_column_int(stmt, 4);
                w.avg_heart_rate = sqlite3_column_int(stmt, 5);
                w.distance_km = sqlite3_column_double(stmt, 6);
                results.push_back(w);
            }
            sqlite3_finalize(stmt);
        }
        return results;
    }

    // ═══════════════ Goals ═══════════════

    void DatabaseService::SaveGoal(const Goal& goal, const Streak& streak)
    {
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "INSERT OR REPLACE INTO goals (type, target, current_streak, longest_streak, last_date) VALUES (?, ?, ?, ?, ?)";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            std::string type;
            switch (goal.type)
            {
            case GoalType::Steps: type = "Steps"; break;
            case GoalType::Calories: type = "Calories"; break;
            case GoalType::Distance: type = "Distance"; break;
            case GoalType::ActiveMinutes: type = "ActiveMinutes"; break;
            case GoalType::Sleep: type = "Sleep"; break;
            }
            sqlite3_bind_text(stmt, 1, type.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 2, goal.target);
            sqlite3_bind_int(stmt, 3, streak.current_days);
            sqlite3_bind_int(stmt, 4, streak.longest_days);
            sqlite3_bind_text(stmt, 5, streak.last_date.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }

    std::vector<std::pair<Goal, Streak>> DatabaseService::GetGoals()
    {
        std::vector<std::pair<Goal, Streak>> results;
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "SELECT type, target, current_streak, longest_streak, last_date FROM goals";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                Goal g;
                Streak s;
                std::string type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                if (type == "Steps") g.type = GoalType::Steps;
                else if (type == "Calories") g.type = GoalType::Calories;
                else if (type == "Distance") g.type = GoalType::Distance;
                else if (type == "ActiveMinutes") g.type = GoalType::ActiveMinutes;
                else g.type = GoalType::Sleep;

                g.target = sqlite3_column_int(stmt, 1);
                s.current_days = sqlite3_column_int(stmt, 2);
                s.longest_days = sqlite3_column_int(stmt, 3);
                auto lastDate = sqlite3_column_text(stmt, 4);
                s.last_date = lastDate ? reinterpret_cast<const char*>(lastDate) : "";
                results.push_back({ g, s });
            }
            sqlite3_finalize(stmt);
        }
        return results;
    }

    // ═══════════════ Achievements ═══════════════

    void DatabaseService::SaveAchievement(int id, bool unlocked, const std::string& date)
    {
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "INSERT OR REPLACE INTO achievements (id, name, is_unlocked, unlock_date) VALUES (?, (SELECT name FROM achievements WHERE id = ?), ?, ?)";

        // First check if exists
        const char* checkSql = "SELECT COUNT(*) FROM achievements WHERE id = ?";
        sqlite3_stmt* checkStmt = nullptr;
        bool exists = false;
        if (sqlite3_prepare_v2(m_db, checkSql, -1, &checkStmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_int(checkStmt, 1, id);
            if (sqlite3_step(checkStmt) == SQLITE_ROW)
                exists = sqlite3_column_int(checkStmt, 0) > 0;
            sqlite3_finalize(checkStmt);
        }

        if (exists)
        {
            const char* updateSql = "UPDATE achievements SET is_unlocked = ?, unlock_date = ? WHERE id = ?";
            if (sqlite3_prepare_v2(m_db, updateSql, -1, &stmt, nullptr) == SQLITE_OK)
            {
                sqlite3_bind_int(stmt, 1, unlocked ? 1 : 0);
                sqlite3_bind_text(stmt, 2, date.c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_int(stmt, 3, id);
                sqlite3_step(stmt);
                sqlite3_finalize(stmt);
            }
        }
        else
        {
            auto achievements = GetAllAchievements();
            for (const auto& a : achievements)
            {
                if (a.id == id)
                {
                    const char* insertSql = "INSERT INTO achievements (id, name, is_unlocked, unlock_date) VALUES (?, ?, ?, ?)";
                    if (sqlite3_prepare_v2(m_db, insertSql, -1, &stmt, nullptr) == SQLITE_OK)
                    {
                        sqlite3_bind_int(stmt, 1, id);
                        sqlite3_bind_text(stmt, 2, a.name.c_str(), -1, SQLITE_TRANSIENT);
                        sqlite3_bind_int(stmt, 3, unlocked ? 1 : 0);
                        sqlite3_bind_text(stmt, 4, date.c_str(), -1, SQLITE_TRANSIENT);
                        sqlite3_step(stmt);
                        sqlite3_finalize(stmt);
                    }
                    break;
                }
            }
        }
    }

    std::vector<Achievement> DatabaseService::GetAchievements()
    {
        auto allAchievements = GetAllAchievements();
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "SELECT id, is_unlocked, unlock_date FROM achievements";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            while (sqlite3_step(stmt) == SQLITE_ROW)
            {
                int id = sqlite3_column_int(stmt, 0);
                bool unlocked = sqlite3_column_int(stmt, 1) != 0;
                auto unlockDate = sqlite3_column_text(stmt, 2);

                for (auto& a : allAchievements)
                {
                    if (a.id == id)
                    {
                        a.is_unlocked = unlocked;
                        if (unlockDate) a.unlock_date = reinterpret_cast<const char*>(unlockDate);
                        break;
                    }
                }
            }
            sqlite3_finalize(stmt);
        }
        return allAchievements;
    }

    // ═══════════════ User Profile ═══════════════

    void DatabaseService::SaveUserProfile(const UserProfile& profile)
    {
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "INSERT OR REPLACE INTO user_profile (id, name, age, weight_kg, height_cm, gender, resting_hr) VALUES (1, ?, ?, ?, ?, ?, ?)";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            sqlite3_bind_text(stmt, 1, profile.name.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 2, profile.age);
            sqlite3_bind_double(stmt, 3, profile.weight_kg);
            sqlite3_bind_double(stmt, 4, profile.height_cm);
            std::string gender = GenderToString(profile.gender);
            sqlite3_bind_text(stmt, 5, gender.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 6, profile.resting_heart_rate);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }

    UserProfile DatabaseService::GetUserProfile()
    {
        UserProfile profile; // defaults
        sqlite3_stmt* stmt = nullptr;
        const char* sql = "SELECT name, age, weight_kg, height_cm, gender, resting_hr FROM user_profile WHERE id = 1";

        if (sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr) == SQLITE_OK)
        {
            if (sqlite3_step(stmt) == SQLITE_ROW)
            {
                auto name = sqlite3_column_text(stmt, 0);
                if (name) profile.name = reinterpret_cast<const char*>(name);
                profile.age = sqlite3_column_int(stmt, 1);
                profile.weight_kg = sqlite3_column_double(stmt, 2);
                profile.height_cm = sqlite3_column_double(stmt, 3);
                auto gender = sqlite3_column_text(stmt, 4);
                if (gender) profile.gender = StringToGender(reinterpret_cast<const char*>(gender));
                profile.resting_heart_rate = sqlite3_column_int(stmt, 5);
            }
            sqlite3_finalize(stmt);
        }
        return profile;
    }

    // ═══════════════ Data Management ═══════════════

    void DatabaseService::ClearAllData()
    {
        ExecuteSQL("DELETE FROM sleep_stages;");
        ExecuteSQL("DELETE FROM sleep_records;");
        ExecuteSQL("DELETE FROM heart_rate_readings;");
        ExecuteSQL("DELETE FROM daily_fitness;");
        ExecuteSQL("DELETE FROM workouts;");
        ExecuteSQL("DELETE FROM goals;");
        ExecuteSQL("DELETE FROM achievements;");
        ExecuteSQL("DELETE FROM user_profile;");
    }
}
