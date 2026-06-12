#pragma once
#include "pch.h"
#include "Models/FitnessData.h"
#include <random>
#include <functional>

namespace FitBandTracker::Services
{
    class SimulatorService
    {
    public:
        static SimulatorService& GetInstance();

        void Connect();
        void Disconnect();
        bool IsConnected() const { return m_connected; }
        int BatteryLevel() const { return m_batteryLevel; }

        // Current totals (accumulated since app start or last reset)
        int GetSteps() const { return m_steps; }
        int GetHeartRate() const { return m_heartRate; }
        int GetCalories() const { return m_calories; }
        double GetDistance() const { return m_distance; }
        int GetActiveMinutes() const { return m_activeMinutes; }
        Models::HeartRateZone GetHeartRateZone() const;

        void SetBaseSteps(int steps) { m_steps = steps; }
        void SetBaseCalories(int cal) { m_calories = cal; }
        void SetBaseDistance(double dist) { m_distance = dist; }
        void SetBaseActiveMinutes(int min) { m_activeMinutes = min; }

        // Callbacks
        std::function<void()> OnDataUpdated;
        std::function<void(bool)> OnConnectionChanged;

        void Tick(); // Called by timer

    private:
        SimulatorService();
        SimulatorService(const SimulatorService&) = delete;

        bool m_connected = false;
        int m_batteryLevel = 85;
        int m_steps = 0;
        int m_heartRate = 72;
        int m_calories = 0;
        double m_distance = 0.0;
        int m_activeMinutes = 0;
        int m_tickCount = 0;

        std::mt19937 m_rng;
    };
}
