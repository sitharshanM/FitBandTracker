#pragma once
#include "GoalsPage.g.h"
#include "ViewModels/GoalsViewModel.h"
namespace winrt::FitBandTracker::implementation {
    struct GoalsPage : GoalsPageT<GoalsPage> {
        GoalsPage();
        FitBandTracker::GoalsViewModel ViewModel() const { return m_vm; }
    private:
        FitBandTracker::GoalsViewModel m_vm{ nullptr };
    };
}
namespace winrt::FitBandTracker::factory_implementation { struct GoalsPage : GoalsPageT<GoalsPage, implementation::GoalsPage> {}; }
