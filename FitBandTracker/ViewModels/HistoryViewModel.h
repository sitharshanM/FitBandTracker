#pragma once
#include "HistoryViewModel.g.h"
#include "ViewModels/RelayCommand.h"
namespace winrt::FitBandTracker::implementation {
    struct HistoryViewModel : HistoryViewModelT<HistoryViewModel> {
        HistoryViewModel();
        winrt::hstring SelectedPeriod() const { return m_period; } void SelectedPeriod(winrt::hstring const& v);
        int32_t AverageSteps() const { return m_avgSteps; } void AverageSteps(int32_t v);
        int32_t AverageCalories() const { return m_avgCal; } void AverageCalories(int32_t v);
        double AverageDistance() const { return m_avgDist; } void AverageDistance(double v);
        int32_t AverageSleep() const { return m_avgSleep; } void AverageSleep(int32_t v);
        int32_t TotalWorkouts() const { return m_totalW; } void TotalWorkouts(int32_t v);
        winrt::Microsoft::UI::Xaml::Input::ICommand SetWeekCommand() const { return m_weekCmd; }
        winrt::Microsoft::UI::Xaml::Input::ICommand SetMonthCommand() const { return m_monthCmd; }
        winrt::Microsoft::UI::Xaml::Input::ICommand ExportCommand() const { return m_exportCmd; }
        winrt::event_token PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& h);
        void PropertyChanged(winrt::event_token const& t) noexcept;
    private:
        void LoadData(); void RPC(winrt::hstring const& n);
        winrt::hstring m_period = L"Week";
        int32_t m_avgSteps=0, m_avgCal=0, m_avgSleep=0, m_totalW=0; double m_avgDist=0;
        winrt::Microsoft::UI::Xaml::Input::ICommand m_weekCmd{nullptr}, m_monthCmd{nullptr}, m_exportCmd{nullptr};
        winrt::event<winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler> m_pc;
    };
}
namespace winrt::FitBandTracker::factory_implementation { struct HistoryViewModel : HistoryViewModelT<HistoryViewModel, implementation::HistoryViewModel> {}; }
