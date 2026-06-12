#include "pch.h"
#include "ViewModels/GoalsViewModel.h"
#if __has_include("GoalsViewModel.g.cpp")
#include "GoalsViewModel.g.cpp"
#endif
#include "Services/DatabaseService.h"
#include "Helpers/Formatters.h"

namespace winrt::FitBandTracker::implementation {
    GoalsViewModel::GoalsViewModel() {
        m_saveCmd = winrt::make<::FitBandTracker::ViewModels::RelayCommand>([this]() {
            auto& db = ::FitBandTracker::Services::DatabaseService::GetInstance();
            db.SaveGoal({::FitBandTracker::Models::GoalType::Steps,m_sg,0,false},{m_cs,m_ls,""});
            db.SaveGoal({::FitBandTracker::Models::GoalType::Calories,m_cg,0,false},{0,0,""});
            db.SaveGoal({::FitBandTracker::Models::GoalType::Distance,m_dg,0,false},{0,0,""});
            db.SaveGoal({::FitBandTracker::Models::GoalType::ActiveMinutes,m_ag,0,false},{0,0,""});
            db.SaveGoal({::FitBandTracker::Models::GoalType::Sleep,m_slg,0,false},{0,0,""});
        });
        LoadData();
    }
    void GoalsViewModel::LoadData() {
        try {
            auto& db = ::FitBandTracker::Services::DatabaseService::GetInstance();
            auto goals = db.GetGoals();
            for (auto& [g,s] : goals) {
                switch(g.type) {
                case ::FitBandTracker::Models::GoalType::Steps: StepGoal(g.target); CurrentStreak(s.current_days); LongestStreak(s.longest_days); break;
                case ::FitBandTracker::Models::GoalType::Calories: CalorieGoal(g.target); break;
                case ::FitBandTracker::Models::GoalType::Distance: DistanceGoal(g.target); break;
                case ::FitBandTracker::Models::GoalType::ActiveMinutes: ActiveGoal(g.target); break;
                case ::FitBandTracker::Models::GoalType::Sleep: SleepGoal(g.target); break;
                }
            }
            auto today = ::FitBandTracker::Helpers::GetCurrentDateString();
            auto fitness = db.GetDailyFitness(today);
            if (fitness) { StepCurrent(fitness->steps); CalorieCurrent(fitness->calories); ActiveCurrent(fitness->active_minutes); }
            auto sleep = db.GetLatestSleepRecord();
            if (sleep) SleepCurrent(sleep->total_minutes);
        } catch (...) {}
    }
    void GoalsViewModel::RPC(winrt::hstring const& n) { m_pc(*this, winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventArgs(n)); }
    winrt::event_token GoalsViewModel::PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& h) { return m_pc.add(h); }
    void GoalsViewModel::PropertyChanged(winrt::event_token const& t) noexcept { m_pc.remove(t); }
    void GoalsViewModel::StepGoal(int32_t v){if(m_sg!=v){m_sg=v;RPC(L"StepGoal");}}
    void GoalsViewModel::CalorieGoal(int32_t v){if(m_cg!=v){m_cg=v;RPC(L"CalorieGoal");}}
    void GoalsViewModel::DistanceGoal(int32_t v){if(m_dg!=v){m_dg=v;RPC(L"DistanceGoal");}}
    void GoalsViewModel::ActiveGoal(int32_t v){if(m_ag!=v){m_ag=v;RPC(L"ActiveGoal");}}
    void GoalsViewModel::SleepGoal(int32_t v){if(m_slg!=v){m_slg=v;RPC(L"SleepGoal");}}
    void GoalsViewModel::StepCurrent(int32_t v){if(m_sc!=v){m_sc=v;RPC(L"StepCurrent");}}
    void GoalsViewModel::CalorieCurrent(int32_t v){if(m_cc!=v){m_cc=v;RPC(L"CalorieCurrent");}}
    void GoalsViewModel::ActiveCurrent(int32_t v){if(m_ac!=v){m_ac=v;RPC(L"ActiveCurrent");}}
    void GoalsViewModel::SleepCurrent(int32_t v){if(m_slc!=v){m_slc=v;RPC(L"SleepCurrent");}}
    void GoalsViewModel::CurrentStreak(int32_t v){if(m_cs!=v){m_cs=v;RPC(L"CurrentStreak");}}
    void GoalsViewModel::LongestStreak(int32_t v){if(m_ls!=v){m_ls=v;RPC(L"LongestStreak");}}
}
