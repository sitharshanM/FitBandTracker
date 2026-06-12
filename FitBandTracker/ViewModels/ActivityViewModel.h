#pragma once
#include "ActivityViewModel.g.h"
#include "ViewModels/RelayCommand.h"

namespace winrt::FitBandTracker::implementation
{
    struct ActivityViewModel : ActivityViewModelT<ActivityViewModel>
    {
        ActivityViewModel();

        int32_t TodaySteps() const { return m_todaySteps; } void TodaySteps(int32_t v);
        int32_t TodayCalories() const { return m_todayCalories; } void TodayCalories(int32_t v);
        double TodayDistance() const { return m_todayDistance; } void TodayDistance(double v);
        int32_t TodayActiveMinutes() const { return m_todayActiveMinutes; } void TodayActiveMinutes(int32_t v);
        bool IsWorkoutActive() const { return m_isWorkoutActive; } void IsWorkoutActive(bool v);
        winrt::hstring WorkoutElapsedTime() const { return m_workoutElapsedTime; } void WorkoutElapsedTime(winrt::hstring const& v);
        winrt::hstring ActiveWorkoutType() const { return m_activeWorkoutType; } void ActiveWorkoutType(winrt::hstring const& v);
        int32_t CurrentHeartRate() const { return m_currentHeartRate; } void CurrentHeartRate(int32_t v);

        winrt::Microsoft::UI::Xaml::Input::ICommand StartWorkoutCommand() const { return m_startCmd; }
        winrt::Microsoft::UI::Xaml::Input::ICommand StopWorkoutCommand() const { return m_stopCmd; }

        winrt::event_token PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& h);
        void PropertyChanged(winrt::event_token const& t) noexcept;

    private:
        void LoadData();
        void RaisePropertyChanged(winrt::hstring const& n);

        int32_t m_todaySteps = 0, m_todayCalories = 0, m_todayActiveMinutes = 0, m_currentHeartRate = 72;
        double m_todayDistance = 0.0;
        bool m_isWorkoutActive = false;
        winrt::hstring m_workoutElapsedTime = L"00:00:00", m_activeWorkoutType = L"Running";
        winrt::Microsoft::UI::Xaml::Input::ICommand m_startCmd{ nullptr }, m_stopCmd{ nullptr };
        winrt::Microsoft::UI::Xaml::DispatcherTimer m_workoutTimer{ nullptr };
        int m_elapsedSeconds = 0;
        winrt::event<winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler> m_propertyChanged;
    };
}
namespace winrt::FitBandTracker::factory_implementation { struct ActivityViewModel : ActivityViewModelT<ActivityViewModel, implementation::ActivityViewModel> {}; }
