#include "pch.h"
#include "Views/SettingsPage.xaml.h"
#if __has_include("SettingsPage.g.cpp")
#include "SettingsPage.g.cpp"
#endif
namespace winrt::FitBandTracker::implementation {
    SettingsPage::SettingsPage() {
        m_vm = winrt::make<FitBandTracker::implementation::SettingsViewModel>();
        InitializeComponent();
    }
}
