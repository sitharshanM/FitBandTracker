#pragma once
#include "DashboardViewModel.g.h"
#include "ViewModels/ViewModelBase.h"
#include "ViewModels/RelayCommand.h"

namespace winrt::FitBandTracker::implementation
{
    struct DashboardViewModel : DashboardViewModelT<DashboardViewModel>
    {
        DashboardViewModel();

        // Properties
        int32_t Steps() const { return m_steps; }
        void Steps(int32_t value);
        int32_t StepGoal() const { return m_stepGoal; }
        void StepGoal(int32_t value);
        double StepProgress() const { return m_stepProgress; }
        void StepProgress(double value);
        int32_t HeartRate() const { return m_heartRate; }
        void HeartRate(int32_t value);
        winrt::hstring HeartRateZoneText() const { return m_heartRateZoneText; }
        void HeartRateZoneText(winrt::hstring const& value);
        int32_t Calories() const { return m_calories; }
        void Calories(int32_t value);
        int32_t CalorieGoal() const { return m_calorieGoal; }
        void CalorieGoal(int32_t value);
        double Distance() const { return m_distance; }
        void Distance(double value);
        int32_t SleepScore() const { return m_sleepScore; }
        void SleepScore(int32_t value);
        winrt::hstring SleepDuration() const { return m_sleepDuration; }
        void SleepDuration(winrt::hstring const& value);
        int32_t ActiveMinutes() const { return m_activeMinutes; }
        void ActiveMinutes(int32_t value);
        int32_t ActiveGoal() const { return m_activeGoal; }
        void ActiveGoal(int32_t value);
        bool IsDeviceConnected() const { return m_isDeviceConnected; }
        void IsDeviceConnected(bool value);
        winrt::hstring StepsDisplay() const { return m_stepsDisplay; }
        void StepsDisplay(winrt::hstring const& value);
        winrt::hstring CaloriesDisplay() const { return m_caloriesDisplay; }
        void CaloriesDisplay(winrt::hstring const& value);
        winrt::hstring DistanceDisplay() const { return m_distanceDisplay; }
        void DistanceDisplay(winrt::hstring const& value);
        winrt::hstring HeartRateDisplay() const { return m_heartRateDisplay; }
        void HeartRateDisplay(winrt::hstring const& value);
        winrt::hstring ActiveMinutesDisplay() const { return m_activeMinutesDisplay; }
        void ActiveMinutesDisplay(winrt::hstring const& value);

        winrt::Microsoft::UI::Xaml::Input::ICommand ConnectCommand() const { return m_connectCommand; }

        // INotifyPropertyChanged
        winrt::event_token PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& handler);
        void PropertyChanged(winrt::event_token const& token) noexcept;

    private:
        void LoadTodayData();
        void OnSimulatorTick();
        void UpdateDisplayStrings();
        void ToggleConnection();
        void RaisePropertyChanged(winrt::hstring const& name);

        int32_t m_steps = 0;
        int32_t m_stepGoal = 10000;
        double m_stepProgress = 0.0;
        int32_t m_heartRate = 72;
        winrt::hstring m_heartRateZoneText = L"Rest";
        int32_t m_calories = 0;
        int32_t m_calorieGoal = 2000;
        double m_distance = 0.0;
        int32_t m_sleepScore = 0;
        winrt::hstring m_sleepDuration = L"--";
        int32_t m_activeMinutes = 0;
        int32_t m_activeGoal = 30;
        bool m_isDeviceConnected = false;
        winrt::hstring m_stepsDisplay = L"0";
        winrt::hstring m_caloriesDisplay = L"0";
        winrt::hstring m_distanceDisplay = L"0.0 km";
        winrt::hstring m_heartRateDisplay = L"-- BPM";
        winrt::hstring m_activeMinutesDisplay = L"0 min";

        winrt::Microsoft::UI::Xaml::Input::ICommand m_connectCommand{ nullptr };
        winrt::Microsoft::UI::Xaml::DispatcherTimer m_timer{ nullptr };
        winrt::event<winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler> m_propertyChanged;
    };
}

namespace winrt::FitBandTracker::factory_implementation
{
    struct DashboardViewModel : DashboardViewModelT<DashboardViewModel, implementation::DashboardViewModel>
    {
    };
}
