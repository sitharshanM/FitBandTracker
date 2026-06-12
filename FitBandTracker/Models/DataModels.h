#pragma once

// Unified include for all model types
#include "Models/FitnessData.h"
#include "Models/SleepData.h"
#include "Models/WorkoutData.h"
#include "Models/GoalData.h"
#include "Models/UserProfile.h"

namespace FitBandTracker::Models
{
    // Struct used for real-time simulator data updates
    struct SimulatorData
    {
        int steps = 0;
        int heart_rate = 0;
        int calories = 0;
        double distance_km = 0.0;
        int active_minutes = 0;
        int battery_level = 85;
    };
}
