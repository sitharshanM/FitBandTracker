#pragma once
#include "SleepPage.g.h"
#include "ViewModels/SleepViewModel.h"
namespace winrt::FitBandTracker::implementation {
    struct SleepPage : SleepPageT<SleepPage> {
        SleepPage();
        FitBandTracker::SleepViewModel ViewModel() const { return m_vm; }

        Microsoft::UI::Xaml::GridLength DoubleToGridLength(double value) const
        {
            return Microsoft::UI::Xaml::GridLength{ value, Microsoft::UI::Xaml::GridUnitType::Star };
        }
    private:
        FitBandTracker::SleepViewModel m_vm{ nullptr };
    };
}
namespace winrt::FitBandTracker::factory_implementation { struct SleepPage : SleepPageT<SleepPage, implementation::SleepPage> {}; }
