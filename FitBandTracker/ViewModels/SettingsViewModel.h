#pragma once
#include "SettingsViewModel.g.h"
#include "ViewModels/RelayCommand.h"
namespace winrt::FitBandTracker::implementation {
    struct SettingsViewModel : SettingsViewModelT<SettingsViewModel> {
        SettingsViewModel();
        winrt::hstring UserName() const{return m_name;} void UserName(winrt::hstring const& v);
        int32_t Age() const{return m_age;} void Age(int32_t v);
        double WeightKg() const{return m_wt;} void WeightKg(double v);
        double HeightCm() const{return m_ht;} void HeightCm(double v);
        winrt::hstring Gender() const{return m_gender;} void Gender(winrt::hstring const& v);
        int32_t RestingHR() const{return m_rhr;} void RestingHR(int32_t v);
        bool IsDarkTheme() const{return m_dark;} void IsDarkTheme(bool v);
        winrt::Microsoft::UI::Xaml::Input::ICommand SaveProfileCommand() const{return m_saveCmd;}
        winrt::Microsoft::UI::Xaml::Input::ICommand ImportSampleDataCommand() const{return m_importCmd;}
        winrt::Microsoft::UI::Xaml::Input::ICommand ClearDataCommand() const{return m_clearCmd;}
        winrt::Microsoft::UI::Xaml::Input::ICommand ToggleThemeCommand() const{return m_themeCmd;}
        winrt::event_token PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& h);
        void PropertyChanged(winrt::event_token const& t) noexcept;
    private:
        void RPC(winrt::hstring const& n);
        winrt::hstring m_name=L"User", m_gender=L"Male";
        int32_t m_age=25, m_rhr=70; double m_wt=70, m_ht=170; bool m_dark=true;
        winrt::Microsoft::UI::Xaml::Input::ICommand m_saveCmd{nullptr},m_importCmd{nullptr},m_clearCmd{nullptr},m_themeCmd{nullptr};
        winrt::event<winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler> m_pc;
    };
}
namespace winrt::FitBandTracker::factory_implementation { struct SettingsViewModel : SettingsViewModelT<SettingsViewModel, implementation::SettingsViewModel> {}; }
