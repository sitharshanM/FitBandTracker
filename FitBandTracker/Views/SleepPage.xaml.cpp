#include "pch.h"
#include "Views/SleepPage.xaml.h"
#if __has_include("SleepPage.g.cpp")
#include "SleepPage.g.cpp"
#endif
namespace winrt::FitBandTracker::implementation {
    SleepPage::SleepPage() {
        m_vm = winrt::make<FitBandTracker::implementation::SleepViewModel>();
        InitializeComponent();
    }
}
