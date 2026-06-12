#include "pch.h"
#include "ViewModels/SleepViewModel.h"
#if __has_include("SleepViewModel.g.cpp")
#include "SleepViewModel.g.cpp"
#endif
#include "Services/DatabaseService.h"
#include "Helpers/Formatters.h"

namespace winrt::FitBandTracker::implementation {
    SleepViewModel::SleepViewModel() {
        try {
            auto sleep = ::FitBandTracker::Services::DatabaseService::GetInstance().GetLatestSleepRecord();
            if (sleep) {
                LastNightScore(sleep->score);
                SleepDuration(winrt::hstring(::FitBandTracker::Helpers::FormatDuration(sleep->total_minutes)));
                Bedtime(winrt::to_hstring(sleep->bedtime));
                WakeTime(winrt::to_hstring(sleep->wake_time));
                int total = sleep->total_minutes > 0 ? sleep->total_minutes : 1;
                for (const auto& s : sleep->stages) {
                    switch (s.stage_type) {
                    case ::FitBandTracker::Models::SleepStageType::Deep: DeepMinutes(s.duration_minutes); DeepPercent(100.0*s.duration_minutes/total); break;
                    case ::FitBandTracker::Models::SleepStageType::Light: LightMinutes(s.duration_minutes); LightPercent(100.0*s.duration_minutes/total); break;
                    case ::FitBandTracker::Models::SleepStageType::REM: RemMinutes(s.duration_minutes); RemPercent(100.0*s.duration_minutes/total); break;
                    case ::FitBandTracker::Models::SleepStageType::Awake: AwakeMinutes(s.duration_minutes); AwakePercent(100.0*s.duration_minutes/total); break;
                    }
                }
                if (sleep->score >= 80) SleepTip(L"Great sleep! Keep up the good routine. \U0001F31F");
                else if (sleep->score >= 60) SleepTip(L"Decent rest. Try limiting screen time before bed. \U0001F4F1");
                else SleepTip(L"Poor sleep quality. Consider going to bed earlier. \U0001F634");
            }
        } catch (...) {}
    }
    void SleepViewModel::RPC(winrt::hstring const& n) { m_pc(*this, winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventArgs(n)); }
    winrt::event_token SleepViewModel::PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& h) { return m_pc.add(h); }
    void SleepViewModel::PropertyChanged(winrt::event_token const& t) noexcept { m_pc.remove(t); }
    void SleepViewModel::LastNightScore(int32_t v) { if(m_score!=v){m_score=v;RPC(L"LastNightScore");} }
    void SleepViewModel::SleepDuration(winrt::hstring const& v) { if(m_duration!=v){m_duration=v;RPC(L"SleepDuration");} }
    void SleepViewModel::Bedtime(winrt::hstring const& v) { if(m_bedtime!=v){m_bedtime=v;RPC(L"Bedtime");} }
    void SleepViewModel::WakeTime(winrt::hstring const& v) { if(m_wakeTime!=v){m_wakeTime=v;RPC(L"WakeTime");} }
    void SleepViewModel::DeepMinutes(int32_t v) { if(m_deep!=v){m_deep=v;RPC(L"DeepMinutes");} }
    void SleepViewModel::LightMinutes(int32_t v) { if(m_light!=v){m_light=v;RPC(L"LightMinutes");} }
    void SleepViewModel::RemMinutes(int32_t v) { if(m_rem!=v){m_rem=v;RPC(L"RemMinutes");} }
    void SleepViewModel::AwakeMinutes(int32_t v) { if(m_awake!=v){m_awake=v;RPC(L"AwakeMinutes");} }
    void SleepViewModel::DeepPercent(double v) { if(m_deepPct!=v){m_deepPct=v;RPC(L"DeepPercent");} }
    void SleepViewModel::LightPercent(double v) { if(m_lightPct!=v){m_lightPct=v;RPC(L"LightPercent");} }
    void SleepViewModel::RemPercent(double v) { if(m_remPct!=v){m_remPct=v;RPC(L"RemPercent");} }
    void SleepViewModel::AwakePercent(double v) { if(m_awakePct!=v){m_awakePct=v;RPC(L"AwakePercent");} }
    void SleepViewModel::SleepTip(winrt::hstring const& v) { if(m_tip!=v){m_tip=v;RPC(L"SleepTip");} }
}
