#include "pch.h"
#include "Views/DashboardPage.xaml.h"
#if __has_include("DashboardPage.g.cpp")
#include "DashboardPage.g.cpp"
#endif
namespace winrt::FitBandTracker::implementation {
    DashboardPage::DashboardPage() {
        m_vm = winrt::make<FitBandTracker::implementation::DashboardViewModel>();
        InitializeComponent();
    }
}
