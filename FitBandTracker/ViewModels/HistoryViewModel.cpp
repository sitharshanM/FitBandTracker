#include "pch.h"
#include "ViewModels/HistoryViewModel.h"
#if __has_include("HistoryViewModel.g.cpp")
#include "HistoryViewModel.g.cpp"
#endif
#include "Services/DatabaseService.h"
#include "Services/ExportService.h"
#include "Helpers/Formatters.h"

namespace winrt::FitBandTracker::implementation {
    HistoryViewModel::HistoryViewModel() {
        m_weekCmd = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() { SelectedPeriod(L"Week"); LoadData(); });
        m_monthCmd = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() { SelectedPeriod(L"Month"); LoadData(); });
        m_exportCmd = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() {
            try {
                auto now = std::chrono::system_clock::now();
                int days = (m_period == L"Week") ? 7 : 30;
                auto start = now - std::chrono::hours(24 * days);
                auto t1 = std::chrono::system_clock::to_time_t(start);
                auto t2 = std::chrono::system_clock::to_time_t(now);
                struct tm tm1, tm2; localtime_s(&tm1, &t1); localtime_s(&tm2, &t2);
                char s1[11], s2[11]; strftime(s1, 11, "%Y-%m-%d", &tm1); strftime(s2, 11, "%Y-%m-%d", &tm2);
                auto data = ::FitBandTracker::Services::DatabaseService::GetInstance().GetFitnessRange(s1, s2);
                ::FitBandTracker::Services::ExportService::ExportFitnessToCSV(data, L"FitBandTracker_Export.csv");
            } catch (...) {}
        });
        LoadData();
    }
    void HistoryViewModel::LoadData() {
        try {
            auto now = std::chrono::system_clock::now();
            int days = (m_period == L"Week") ? 7 : 30;
            auto start = now - std::chrono::hours(24 * days);
            auto t1 = std::chrono::system_clock::to_time_t(start);
            auto t2 = std::chrono::system_clock::to_time_t(now);
            struct tm tm1, tm2; localtime_s(&tm1, &t1); localtime_s(&tm2, &t2);
            char s1[11], s2[11]; strftime(s1, 11, "%Y-%m-%d", &tm1); strftime(s2, 11, "%Y-%m-%d", &tm2);
            auto& db = ::FitBandTracker::Services::DatabaseService::GetInstance();
            auto fitness = db.GetFitnessRange(s1, s2);
            if (!fitness.empty()) {
                int sumS=0, sumC=0, sumA=0; double sumD=0;
                for (auto& f : fitness) { sumS+=f.steps; sumC+=f.calories; sumD+=f.distance_km; sumA+=f.avg_heart_rate; }
                int n = (int)fitness.size();
                AverageSteps(sumS/n); AverageCalories(sumC/n); AverageDistance(sumD/n); AverageSleep(sumA/n);
            }
            auto workouts = db.GetWorkoutRange(s1, s2);
            TotalWorkouts((int)workouts.size());
        } catch (...) {}
    }
    void HistoryViewModel::RPC(winrt::hstring const& n) { m_pc(*this, winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventArgs(n)); }
    winrt::event_token HistoryViewModel::PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& h) { return m_pc.add(h); }
    void HistoryViewModel::PropertyChanged(winrt::event_token const& t) noexcept { m_pc.remove(t); }
    void HistoryViewModel::SelectedPeriod(winrt::hstring const& v) { if(m_period!=v){m_period=v;RPC(L"SelectedPeriod");} }
    void HistoryViewModel::AverageSteps(int32_t v) { if(m_avgSteps!=v){m_avgSteps=v;RPC(L"AverageSteps");} }
    void HistoryViewModel::AverageCalories(int32_t v) { if(m_avgCal!=v){m_avgCal=v;RPC(L"AverageCalories");} }
    void HistoryViewModel::AverageDistance(double v) { if(m_avgDist!=v){m_avgDist=v;RPC(L"AverageDistance");} }
    void HistoryViewModel::AverageSleep(int32_t v) { if(m_avgSleep!=v){m_avgSleep=v;RPC(L"AverageSleep");} }
    void HistoryViewModel::TotalWorkouts(int32_t v) { if(m_totalW!=v){m_totalW=v;RPC(L"TotalWorkouts");} }
}
