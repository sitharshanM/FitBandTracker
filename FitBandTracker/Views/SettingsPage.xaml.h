#pragma once
#include "SettingsPage.g.h"
#include "ViewModels/SettingsViewModel.h"
namespace winrt::FitBandTracker::implementation {
    struct SettingsPage : SettingsPageT<SettingsPage> {
        SettingsPage();
        FitBandTracker::SettingsViewModel ViewModel() const { return m_vm; }
    private:
        FitBandTracker::SettingsViewModel m_vm{ nullptr };
    };
}
namespace winrt::FitBandTracker::factory_implementation { struct SettingsPage : SettingsPageT<SettingsPage, implementation::SettingsPage> {}; }
