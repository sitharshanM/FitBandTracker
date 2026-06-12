#pragma once
#include "ActivityPage.g.h"
#include "ViewModels/ActivityViewModel.h"
namespace winrt::FitBandTracker::implementation {
    struct ActivityPage : ActivityPageT<ActivityPage> {
        ActivityPage();
        FitBandTracker::ActivityViewModel ViewModel() const { return m_vm; }
    private:
        FitBandTracker::ActivityViewModel m_vm{ nullptr };
    };
}
namespace winrt::FitBandTracker::factory_implementation { struct ActivityPage : ActivityPageT<ActivityPage, implementation::ActivityPage> {}; }
