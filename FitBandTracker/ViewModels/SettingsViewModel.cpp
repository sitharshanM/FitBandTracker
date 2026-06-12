#include "pch.h"
#include "ViewModels/SettingsViewModel.h"
#if __has_include("SettingsViewModel.g.cpp")
#include "SettingsViewModel.g.cpp"
#endif
#include "Services/DatabaseService.h"
#include "Helpers/DataGenerator.h"
#include "Models/UserProfile.h"

namespace winrt::FitBandTracker::implementation {
    SettingsViewModel::SettingsViewModel() {
        m_saveCmd = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() {
            ::FitBandTracker::Models::UserProfile p;
            p.name = winrt::to_string(m_name); p.age = m_age; p.weight_kg = m_wt;
            p.height_cm = m_ht; p.resting_heart_rate = m_rhr;
            p.gender = ::FitBandTracker::Models::StringToGender(winrt::to_string(m_gender));
            ::FitBandTracker::Services::DatabaseService::GetInstance().SaveUserProfile(p);
        });
        m_importCmd = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() {
            ::FitBandTracker::Helpers::DataGenerator::SeedDatabase(
                ::FitBandTracker::Services::DatabaseService::GetInstance());
        });
        m_clearCmd = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() {
            ::FitBandTracker::Services::DatabaseService::GetInstance().ClearAllData();
        });
        m_themeCmd = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() {
            IsDarkTheme(!m_dark);
        });
        // Load profile
        try {
            auto p = ::FitBandTracker::Services::DatabaseService::GetInstance().GetUserProfile();
            UserName(winrt::to_hstring(p.name)); Age(p.age); WeightKg(p.weight_kg);
            HeightCm(p.height_cm); RestingHR(p.resting_heart_rate);
            Gender(winrt::to_hstring(::FitBandTracker::Models::GenderToString(p.gender)));
        } catch (...) {}
    }
    void SettingsViewModel::RPC(winrt::hstring const& n) { m_pc(*this, winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventArgs(n)); }
    winrt::event_token SettingsViewModel::PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& h) { return m_pc.add(h); }
    void SettingsViewModel::PropertyChanged(winrt::event_token const& t) noexcept { m_pc.remove(t); }
    void SettingsViewModel::UserName(winrt::hstring const& v){if(m_name!=v){m_name=v;RPC(L"UserName");}}
    void SettingsViewModel::Age(int32_t v){if(m_age!=v){m_age=v;RPC(L"Age");}}
    void SettingsViewModel::WeightKg(double v){if(m_wt!=v){m_wt=v;RPC(L"WeightKg");}}
    void SettingsViewModel::HeightCm(double v){if(m_ht!=v){m_ht=v;RPC(L"HeightCm");}}
    void SettingsViewModel::Gender(winrt::hstring const& v){if(m_gender!=v){m_gender=v;RPC(L"Gender");}}
    void SettingsViewModel::RestingHR(int32_t v){if(m_rhr!=v){m_rhr=v;RPC(L"RestingHR");}}
    void SettingsViewModel::IsDarkTheme(bool v){if(m_dark!=v){m_dark=v;RPC(L"IsDarkTheme");}}
}
