#include "pch.h"
#include "Services/SimulatorService.h"

using namespace FitBandTracker::Models;

namespace FitBandTracker::Services
{
    SimulatorService::SimulatorService()
        : m_rng(std::random_device{}())
    {
    }

    SimulatorService& SimulatorService::GetInstance()
    {
        static SimulatorService instance;
        return instance;
    }

    void SimulatorService::Connect()
    {
        m_connected = true;
        m_batteryLevel = 85;
        m_tickCount = 0;
        if (OnConnectionChanged) OnConnectionChanged(true);
    }

    void SimulatorService::Disconnect()
    {
        m_connected = false;
        if (OnConnectionChanged) OnConnectionChanged(false);
    }

    HeartRateZone SimulatorService::GetHeartRateZone() const
    {
        if (m_heartRate < 100) return HeartRateZone::Rest;
        if (m_heartRate < 130) return HeartRateZone::FatBurn;
        if (m_heartRate < 155) return HeartRateZone::Cardio;
        return HeartRateZone::Peak;
    }

    void SimulatorService::Tick()
    {
        if (!m_connected) return;

        m_tickCount++;

        // Steps: increment by 5-20
        std::uniform_int_distribution<int> stepDist(5, 20);
        m_steps += stepDist(m_rng);

        // Heart rate: fluctuate around base with ±5 variation
        // Simulate activity periods
        int baseHR = 72;
        if (m_tickCount % 40 < 10) baseHR = 72;      // Resting
        else if (m_tickCount % 40 < 25) baseHR = 115; // Light activity
        else if (m_tickCount % 40 < 35) baseHR = 140; // Cardio
        else baseHR = 85;                              // Cool down

        std::uniform_int_distribution<int> hrDist(-5, 5);
        m_heartRate = std::clamp(baseHR + hrDist(m_rng), 55, 185);

        // Calories: based on heart rate
        int calIncrement = 1;
        if (m_heartRate > 100) calIncrement = 3;
        if (m_heartRate > 130) calIncrement = 5;
        if (m_heartRate > 155) calIncrement = 8;
        m_calories += calIncrement;

        // Distance: from steps (avg stride 0.75m)
        m_distance = m_steps * 0.00075;

        // Active minutes: increment if HR > 100
        if (m_heartRate > 100 && m_tickCount % 20 == 0)
        {
            m_activeMinutes++;
        }

        // Battery drain (very slow)
        if (m_tickCount % 100 == 0 && m_batteryLevel > 5)
        {
            m_batteryLevel--;
        }

        if (OnDataUpdated) OnDataUpdated();
    }
}
