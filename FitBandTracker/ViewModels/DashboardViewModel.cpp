#include "pch.h"
#include "ViewModels/DashboardViewModel.h"

#if __has_include("DashboardViewModel.g.cpp")
#include "DashboardViewModel.g.cpp"
#endif

#include "Services/DatabaseService.h"
#include "Services/SimulatorService.h"
#include "Helpers/Formatters.h"

using namespace winrt;
using namespace winrt::Microsoft::UI::Xaml;

namespace winrt::FitBandTracker::implementation
{
    DashboardViewModel::DashboardViewModel()
    {
        m_connectCommand = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() { ToggleConnection(); });

        // Setup timer for real-time updates (3 second interval)
        m_timer = DispatcherTimer();
        m_timer.Interval(std::chrono::seconds(3));
        m_timer.Tick([this](auto&&, auto&&) { OnSimulatorTick(); });

        LoadTodayData();
    }

    void DashboardViewModel::LoadTodayData()
    {
        try
        {
            auto& db = ::FitBandTracker::Services::DatabaseService::GetInstance();
            std::string today = ::FitBandTracker::Helpers::GetCurrentDateString();

            auto fitness = db.GetDailyFitness(today);
            if (fitness)
            {
                Steps(fitness->steps);
                Calories(fitness->calories);
                Distance(fitness->distance_km);
                ActiveMinutes(fitness->active_minutes);
                HeartRate(fitness->avg_heart_rate);
            }

            auto sleep = db.GetLatestSleepRecord();
            if (sleep)
            {
                SleepScore(sleep->score);
                SleepDuration(winrt::hstring(::FitBandTracker::Helpers::FormatDuration(sleep->total_minutes)));
            }

            // Load goals
            auto goals = db.GetGoals();
            for (const auto& [goal, streak] : goals)
            {
                switch (goal.type)
                {
                case ::FitBandTracker::Models::GoalType::Steps: StepGoal(goal.target); break;
                case ::FitBandTracker::Models::GoalType::Calories: CalorieGoal(goal.target); break;
                case ::FitBandTracker::Models::GoalType::ActiveMinutes: ActiveGoal(goal.target); break;
                default: break;
                }
            }

            // Set simulator base values
            auto& sim = ::FitBandTracker::Services::SimulatorService::GetInstance();
            sim.SetBaseSteps(m_steps);
            sim.SetBaseCalories(m_calories);
            sim.SetBaseDistance(m_distance);
            sim.SetBaseActiveMinutes(m_activeMinutes);

            StepProgress(m_stepGoal > 0 ? static_cast<double>(m_steps) / m_stepGoal : 0.0);
            UpdateDisplayStrings();
        }
        catch (...) {}
    }

    void DashboardViewModel::ToggleConnection()
    {
        auto& sim = ::FitBandTracker::Services::SimulatorService::GetInstance();
        if (sim.IsConnected())
        {
            sim.Disconnect();
            m_timer.Stop();
            IsDeviceConnected(false);
        }
        else
        {
            sim.Connect();
            m_timer.Start();
            IsDeviceConnected(true);
        }
    }

    void DashboardViewModel::OnSimulatorTick()
    {
        auto& sim = ::FitBandTracker::Services::SimulatorService::GetInstance();
        sim.Tick();

        Steps(sim.GetSteps());
        HeartRate(sim.GetHeartRate());
        Calories(sim.GetCalories());
        Distance(sim.GetDistance());
        ActiveMinutes(sim.GetActiveMinutes());
        StepProgress(m_stepGoal > 0 ? static_cast<double>(m_steps) / m_stepGoal : 0.0);

        // Update HR zone
        auto zone = sim.GetHeartRateZone();
        switch (zone)
        {
        case ::FitBandTracker::Models::HeartRateZone::Rest: HeartRateZoneText(L"Rest"); break;
        case ::FitBandTracker::Models::HeartRateZone::FatBurn: HeartRateZoneText(L"Fat Burn"); break;
        case ::FitBandTracker::Models::HeartRateZone::Cardio: HeartRateZoneText(L"Cardio"); break;
        case ::FitBandTracker::Models::HeartRateZone::Peak: HeartRateZoneText(L"Peak"); break;
        }

        UpdateDisplayStrings();
    }

    void DashboardViewModel::UpdateDisplayStrings()
    {
        StepsDisplay(winrt::hstring(::FitBandTracker::Helpers::FormatWithCommas(m_steps)));
        CaloriesDisplay(winrt::hstring(::FitBandTracker::Helpers::FormatWithCommas(m_calories)));
        DistanceDisplay(winrt::hstring(::FitBandTracker::Helpers::FormatDistance(m_distance)));
        HeartRateDisplay(winrt::hstring(::FitBandTracker::Helpers::FormatHeartRate(m_heartRate)));
        ActiveMinutesDisplay(winrt::hstring(std::to_wstring(m_activeMinutes) + L" min"));
    }

    void DashboardViewModel::RaisePropertyChanged(hstring const& name)
    {
        m_propertyChanged(*this, Microsoft::UI::Xaml::Data::PropertyChangedEventArgs(name));
    }

    winrt::event_token DashboardViewModel::PropertyChanged(Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& handler)
    { return m_propertyChanged.add(handler); }
    void DashboardViewModel::PropertyChanged(winrt::event_token const& token) noexcept
    { m_propertyChanged.remove(token); }

    // Property setters with change notification
    void DashboardViewModel::Steps(int32_t v) { if (m_steps != v) { m_steps = v; RaisePropertyChanged(L"Steps"); } }
    void DashboardViewModel::StepGoal(int32_t v) { if (m_stepGoal != v) { m_stepGoal = v; RaisePropertyChanged(L"StepGoal"); } }
    void DashboardViewModel::StepProgress(double v) { if (m_stepProgress != v) { m_stepProgress = v; RaisePropertyChanged(L"StepProgress"); } }
    void DashboardViewModel::HeartRate(int32_t v) { if (m_heartRate != v) { m_heartRate = v; RaisePropertyChanged(L"HeartRate"); } }
    void DashboardViewModel::HeartRateZoneText(hstring const& v) { if (m_heartRateZoneText != v) { m_heartRateZoneText = v; RaisePropertyChanged(L"HeartRateZoneText"); } }
    void DashboardViewModel::Calories(int32_t v) { if (m_calories != v) { m_calories = v; RaisePropertyChanged(L"Calories"); } }
    void DashboardViewModel::CalorieGoal(int32_t v) { if (m_calorieGoal != v) { m_calorieGoal = v; RaisePropertyChanged(L"CalorieGoal"); } }
    void DashboardViewModel::Distance(double v) { if (m_distance != v) { m_distance = v; RaisePropertyChanged(L"Distance"); } }
    void DashboardViewModel::SleepScore(int32_t v) { if (m_sleepScore != v) { m_sleepScore = v; RaisePropertyChanged(L"SleepScore"); } }
    void DashboardViewModel::SleepDuration(hstring const& v) { if (m_sleepDuration != v) { m_sleepDuration = v; RaisePropertyChanged(L"SleepDuration"); } }
    void DashboardViewModel::ActiveMinutes(int32_t v) { if (m_activeMinutes != v) { m_activeMinutes = v; RaisePropertyChanged(L"ActiveMinutes"); } }
    void DashboardViewModel::ActiveGoal(int32_t v) { if (m_activeGoal != v) { m_activeGoal = v; RaisePropertyChanged(L"ActiveGoal"); } }
    void DashboardViewModel::IsDeviceConnected(bool v) { if (m_isDeviceConnected != v) { m_isDeviceConnected = v; RaisePropertyChanged(L"IsDeviceConnected"); } }
    void DashboardViewModel::StepsDisplay(hstring const& v) { if (m_stepsDisplay != v) { m_stepsDisplay = v; RaisePropertyChanged(L"StepsDisplay"); } }
    void DashboardViewModel::CaloriesDisplay(hstring const& v) { if (m_caloriesDisplay != v) { m_caloriesDisplay = v; RaisePropertyChanged(L"CaloriesDisplay"); } }
    void DashboardViewModel::DistanceDisplay(hstring const& v) { if (m_distanceDisplay != v) { m_distanceDisplay = v; RaisePropertyChanged(L"DistanceDisplay"); } }
    void DashboardViewModel::HeartRateDisplay(hstring const& v) { if (m_heartRateDisplay != v) { m_heartRateDisplay = v; RaisePropertyChanged(L"HeartRateDisplay"); } }
    void DashboardViewModel::ActiveMinutesDisplay(hstring const& v) { if (m_activeMinutesDisplay != v) { m_activeMinutesDisplay = v; RaisePropertyChanged(L"ActiveMinutesDisplay"); } }
}
