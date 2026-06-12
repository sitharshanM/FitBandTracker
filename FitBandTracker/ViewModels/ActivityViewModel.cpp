#include "pch.h"
#include "ViewModels/ActivityViewModel.h"
#if __has_include("ActivityViewModel.g.cpp")
#include "ActivityViewModel.g.cpp"
#endif
#include "Services/DatabaseService.h"
#include "Services/SimulatorService.h"
#include "Helpers/Formatters.h"
using namespace FitBandTracker::Services;
using namespace FitBandTracker::Helpers;
using namespace FitBandTracker::Models;

namespace winrt::FitBandTracker::implementation
{
    ActivityViewModel::ActivityViewModel()
    {
        m_startCmd = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() {
            IsWorkoutActive(true); m_elapsedSeconds = 0;
            m_workoutTimer = winrt::Microsoft::UI::Xaml::DispatcherTimer();
            m_workoutTimer.Interval(std::chrono::seconds(1));
            m_workoutTimer.Tick([this](auto&&, auto&&) {
                m_elapsedSeconds++;
                int h = m_elapsedSeconds / 3600, m = (m_elapsedSeconds % 3600) / 60, s = m_elapsedSeconds % 60;
                wchar_t buf[9]; swprintf_s(buf, L"%02d:%02d:%02d", h, m, s);
                WorkoutElapsedTime(buf);
                auto& sim = SimulatorService::GetInstance();
                CurrentHeartRate(sim.IsConnected() ? sim.GetHeartRate() : 72 + (rand() % 40));
            });
            m_workoutTimer.Start();
        });
        m_stopCmd = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() {
            IsWorkoutActive(false);
            if (m_workoutTimer) { m_workoutTimer.Stop(); m_workoutTimer = nullptr; }
            // Save workout to DB
            try {
                Workout w; w.type = WorkoutType::Running;
                w.start_time = GetCurrentDateString() + "T" + GetCurrentTimeString();
                w.duration_minutes = m_elapsedSeconds / 60; w.calories = m_elapsedSeconds / 5;
                w.avg_heart_rate = m_currentHeartRate; w.distance_km = m_elapsedSeconds * 0.002;
                DatabaseService::GetInstance().SaveWorkout(w);
            } catch (...) {}
        });
        LoadData();
    }

    void ActivityViewModel::LoadData()
    {
        try {
            auto& db = DatabaseService::GetInstance();
            auto today = GetCurrentDateString();
            auto fitness = db.GetDailyFitness(today);
            if (fitness) { TodaySteps(fitness->steps); TodayCalories(fitness->calories); TodayDistance(fitness->distance_km); TodayActiveMinutes(fitness->active_minutes); }
        } catch (...) {}
    }

    void ActivityViewModel::RaisePropertyChanged(winrt::hstring const& n) { m_propertyChanged(*this, winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventArgs(n)); }
    winrt::event_token ActivityViewModel::PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& h) { return m_propertyChanged.add(h); }
    void ActivityViewModel::PropertyChanged(winrt::event_token const& t) noexcept { m_propertyChanged.remove(t); }

    void ActivityViewModel::TodaySteps(int32_t v) { if (m_todaySteps != v) { m_todaySteps = v; RaisePropertyChanged(L"TodaySteps"); } }
    void ActivityViewModel::TodayCalories(int32_t v) { if (m_todayCalories != v) { m_todayCalories = v; RaisePropertyChanged(L"TodayCalories"); } }
    void ActivityViewModel::TodayDistance(double v) { if (m_todayDistance != v) { m_todayDistance = v; RaisePropertyChanged(L"TodayDistance"); } }
    void ActivityViewModel::TodayActiveMinutes(int32_t v) { if (m_todayActiveMinutes != v) { m_todayActiveMinutes = v; RaisePropertyChanged(L"TodayActiveMinutes"); } }
    void ActivityViewModel::IsWorkoutActive(bool v) { if (m_isWorkoutActive != v) { m_isWorkoutActive = v; RaisePropertyChanged(L"IsWorkoutActive"); } }
    void ActivityViewModel::WorkoutElapsedTime(winrt::hstring const& v) { if (m_workoutElapsedTime != v) { m_workoutElapsedTime = v; RaisePropertyChanged(L"WorkoutElapsedTime"); } }
    void ActivityViewModel::ActiveWorkoutType(winrt::hstring const& v) { if (m_activeWorkoutType != v) { m_activeWorkoutType = v; RaisePropertyChanged(L"ActiveWorkoutType"); } }
    void ActivityViewModel::CurrentHeartRate(int32_t v) { if (m_currentHeartRate != v) { m_currentHeartRate = v; RaisePropertyChanged(L"CurrentHeartRate"); } }
}

