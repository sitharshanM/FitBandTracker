#include "pch.h"
#include "Views/GoalsPage.xaml.h"
#if __has_include("GoalsPage.g.cpp")
#include "GoalsPage.g.cpp"
#endif
namespace winrt::FitBandTracker::implementation {
    GoalsPage::GoalsPage() {
        m_vm = winrt::make<FitBandTracker::implementation::GoalsViewModel>();
        InitializeComponent();
    }
}
