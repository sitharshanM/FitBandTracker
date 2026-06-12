#include "pch.h"
#include "Views/ActivityPage.xaml.h"
#if __has_include("ActivityPage.g.cpp")
#include "ActivityPage.g.cpp"
#endif
namespace winrt::FitBandTracker::implementation {
    ActivityPage::ActivityPage() {
        m_vm = winrt::make<FitBandTracker::implementation::ActivityViewModel>();
        InitializeComponent();
    }
}
