#pragma once
#include "GoalsViewModel.g.h"
#include "ViewModels/RelayCommand.h"
namespace winrt::FitBandTracker::implementation {
struct GoalsViewModel : GoalsViewModelT<GoalsViewModel> {
  GoalsViewModel();
  int32_t StepGoal() const { return m_sg; }
  void StepGoal(int32_t v);
  int32_t CalorieGoal() const { return m_cg; }
  void CalorieGoal(int32_t v);
  int32_t DistanceGoal() const { return m_dg; }
  void DistanceGoal(int32_t v);
  int32_t ActiveGoal() const { return m_ag; }
  void ActiveGoal(int32_t v);
  int32_t SleepGoal() const { return m_slg; }
  void SleepGoal(int32_t v);
  int32_t StepCurrent() const { return m_sc; }
  void StepCurrent(int32_t v);
  int32_t CalorieCurrent() const { return m_cc; }
  void CalorieCurrent(int32_t v);
  int32_t ActiveCurrent() const { return m_ac; }
  void ActiveCurrent(int32_t v);
  int32_t SleepCurrent() const { return m_slc; }
  void SleepCurrent(int32_t v);
  int32_t CurrentStreak() const { return m_cs; }
  void CurrentStreak(int32_t v);
  int32_t LongestStreak() const { return m_ls; }
  void LongestStreak(int32_t v);
  winrt::Microsoft::UI::Xaml::Input::ICommand SaveGoalsCommand() const {
    return m_saveCmd;
  }
  winrt::event_token PropertyChanged(
      winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const &h);
  void PropertyChanged(winrt::event_token const &t) noexcept;

private:
  void LoadData();
  void RPC(winrt::hstring const &n);
  int32_t m_sg = 10000, m_cg = 2000, m_dg = 5, m_ag = 30, m_slg = 420, m_sc = 0,
          m_cc = 0, m_ac = 0, m_slc = 0, m_cs = 0, m_ls = 0;
  winrt::Microsoft::UI::Xaml::Input::ICommand m_saveCmd{nullptr};
  winrt::event<winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler>
      m_pc;
};
} // namespace winrt::FitBandTracker::implementation
namespace winrt::FitBandTracker::factory_implementation {
struct GoalsViewModel
    : GoalsViewModelT<GoalsViewModel, implementation::GoalsViewModel> {};
} // namespace winrt::FitBandTracker::factory_implementation
