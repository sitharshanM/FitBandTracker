#pragma once
#include "DashboardPage.g.h"
#include "ViewModels/DashboardViewModel.h"
namespace winrt::FitBandTracker::implementation {
    struct DashboardPage : DashboardPageT<DashboardPage> {
        DashboardPage();
        FitBandTracker::DashboardViewModel ViewModel() const { return m_vm; }
    private:
        FitBandTracker::DashboardViewModel m_vm{ nullptr };
    };
}
namespace winrt::FitBandTracker::factory_implementation { struct DashboardPage : DashboardPageT<DashboardPage, implementation::DashboardPage> {}; }
