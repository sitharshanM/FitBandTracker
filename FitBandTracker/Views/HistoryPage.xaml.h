#pragma once
#include "HistoryPage.g.h"
#include "ViewModels/HistoryViewModel.h"
namespace winrt::FitBandTracker::implementation {
    struct HistoryPage : HistoryPageT<HistoryPage> {
        HistoryPage();
        FitBandTracker::HistoryViewModel ViewModel() const { return m_vm; }
    private:
        FitBandTracker::HistoryViewModel m_vm{ nullptr };
    };
}
namespace winrt::FitBandTracker::factory_implementation { struct HistoryPage : HistoryPageT<HistoryPage, implementation::HistoryPage> {}; }
