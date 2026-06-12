#include "pch.h"
#include "Views/HistoryPage.xaml.h"
#if __has_include("HistoryPage.g.cpp")
#include "HistoryPage.g.cpp"
#endif
namespace winrt::FitBandTracker::implementation {
    HistoryPage::HistoryPage() {
        m_vm = winrt::make<FitBandTracker::implementation::HistoryViewModel>();
        InitializeComponent();
    }
}
