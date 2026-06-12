#pragma once
#include "SleepViewModel.g.h"
namespace winrt::FitBandTracker::implementation {
    struct SleepViewModel : SleepViewModelT<SleepViewModel> {
        SleepViewModel();
        int32_t LastNightScore() const { return m_score; } void LastNightScore(int32_t v);
        winrt::hstring SleepDuration() const { return m_duration; } void SleepDuration(winrt::hstring const& v);
        winrt::hstring Bedtime() const { return m_bedtime; } void Bedtime(winrt::hstring const& v);
        winrt::hstring WakeTime() const { return m_wakeTime; } void WakeTime(winrt::hstring const& v);
        int32_t DeepMinutes() const { return m_deep; } void DeepMinutes(int32_t v);
        int32_t LightMinutes() const { return m_light; } void LightMinutes(int32_t v);
        int32_t RemMinutes() const { return m_rem; } void RemMinutes(int32_t v);
        int32_t AwakeMinutes() const { return m_awake; } void AwakeMinutes(int32_t v);
        double DeepPercent() const { return m_deepPct; } void DeepPercent(double v);
        double LightPercent() const { return m_lightPct; } void LightPercent(double v);
        double RemPercent() const { return m_remPct; } void RemPercent(double v);
        double AwakePercent() const { return m_awakePct; } void AwakePercent(double v);
        winrt::hstring SleepTip() const { return m_tip; } void SleepTip(winrt::hstring const& v);
        winrt::event_token PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& h);
        void PropertyChanged(winrt::event_token const& t) noexcept;
    private:
        void RPC(winrt::hstring const& n);
        int32_t m_score=0, m_deep=0, m_light=0, m_rem=0, m_awake=0;
        double m_deepPct=0, m_lightPct=0, m_remPct=0, m_awakePct=0;
        winrt::hstring m_duration=L"--", m_bedtime=L"--", m_wakeTime=L"--", m_tip=L"";
        winrt::event<winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler> m_pc;
    };
}
namespace winrt::FitBandTracker::factory_implementation { struct SleepViewModel : SleepViewModelT<SleepViewModel, implementation::SleepViewModel> {}; }
