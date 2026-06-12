#pragma once

#include "MainWindow.g.h"

namespace winrt::FitBandTracker::implementation
{
    struct MainWindow : MainWindowT<MainWindow>
    {
        MainWindow();

        void NavView_SelectionChanged(
            Microsoft::UI::Xaml::Controls::NavigationView const& sender,
            Microsoft::UI::Xaml::Controls::NavigationViewSelectionChangedEventArgs const& args);

        void NavView_Loaded(
            Windows::Foundation::IInspectable const& sender,
            Microsoft::UI::Xaml::RoutedEventArgs const& e);

    private:
        void NavigateToPage(winrt::hstring const& tag);
        void SetupTitleBar();
        void SetupKeyboardShortcuts();
        void UpdateConnectionStatus(bool connected);

        Microsoft::UI::Xaml::DispatcherTimer m_connectionAnimTimer{ nullptr };
    };
}

namespace winrt::FitBandTracker::factory_implementation
{
    struct MainWindow : MainWindowT<MainWindow, implementation::MainWindow>
    {
    };
}
