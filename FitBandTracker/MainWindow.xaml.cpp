#include "pch.h"
#include "MainWindow.xaml.h"

#if __has_include("MainWindow.g.cpp")
#include "MainWindow.g.cpp"
#endif

#include <winrt/Microsoft.UI.Xaml.Media.Animation.h>

using namespace winrt;
using namespace winrt::Microsoft::UI::Xaml;
using namespace winrt::Microsoft::UI::Xaml::Controls;
using namespace winrt::Microsoft::UI::Xaml::Media;
using namespace winrt::Microsoft::UI::Xaml::Input;

namespace winrt::FitBandTracker::implementation
{
    MainWindow::MainWindow()
    {
        InitializeComponent();

        // Apply Mica backdrop for premium Windows 11 look
        SystemBackdrop(MicaBackdrop());

        // Setup custom title bar
        SetupTitleBar();

        // Set initial window size
        auto appWindow = this->AppWindow();
        if (appWindow)
        {
            appWindow.Resize({ 1400, 900 });

            // Center on screen
            auto displayArea = Microsoft::UI::Windowing::DisplayArea::GetFromWindowId(
                appWindow.Id(), Microsoft::UI::Windowing::DisplayAreaFallback::Primary);
            if (displayArea)
            {
                auto workArea = displayArea.WorkArea();
                int x = (workArea.Width - 1400) / 2 + workArea.X;
                int y = (workArea.Height - 900) / 2 + workArea.Y;
                appWindow.Move({ x, y });
            }
        }

        // Set dark theme as default
        if (Content())
        {
            Content().as<FrameworkElement>().RequestedTheme(ElementTheme::Dark);
        }
    }

    void MainWindow::SetupTitleBar()
    {
        // Extend content into title bar area
        ExtendsContentIntoTitleBar(true);
        SetTitleBar(AppTitleBar());
    }

    void MainWindow::SetupKeyboardShortcuts()
    {
        // Keyboard shortcuts are handled via KeyboardAccelerators on NavigationViewItems
        // This is called after the NavView is loaded
    }

    void MainWindow::NavView_Loaded(
        [[maybe_unused]] IInspectable const& sender,
        [[maybe_unused]] RoutedEventArgs const& e)
    {
        // Select Dashboard by default
        NavView().SelectedItem(NavItemDashboard());
        NavigateToPage(L"Dashboard");
    }

    void MainWindow::NavView_SelectionChanged(
        [[maybe_unused]] NavigationView const& sender,
        NavigationViewSelectionChangedEventArgs const& args)
    {
        if (auto selectedItem = args.SelectedItem())
        {
            if (auto navItem = selectedItem.try_as<NavigationViewItem>())
            {
                auto tag = unbox_value<hstring>(navItem.Tag());
                NavigateToPage(tag);

                // Update header text
                auto content = navItem.Content();
                if (content)
                {
                    PageHeaderText().Text(unbox_value<hstring>(content));
                }
            }
        }
    }

    void MainWindow::NavigateToPage(hstring const& tag)
    {
        Windows::UI::Xaml::Interop::TypeName pageType{ L"", Windows::UI::Xaml::Interop::TypeKind::Metadata };

        if (tag == L"Dashboard")
        {
            pageType = xaml_typename<FitBandTracker::DashboardPage>();
        }
        else if (tag == L"Activity")
        {
            pageType = xaml_typename<FitBandTracker::ActivityPage>();
        }
        else if (tag == L"Sleep")
        {
            pageType = xaml_typename<FitBandTracker::SleepPage>();
        }
        else if (tag == L"History")
        {
            pageType = xaml_typename<FitBandTracker::HistoryPage>();
        }
        else if (tag == L"Goals")
        {
            pageType = xaml_typename<FitBandTracker::GoalsPage>();
        }
        else if (tag == L"Settings")
        {
            pageType = xaml_typename<FitBandTracker::SettingsPage>();
        }

        if (!pageType.Name.empty())
        {
            ContentFrame().Navigate(pageType, nullptr,
                Microsoft::UI::Xaml::Media::Animation::DrillInNavigationTransitionInfo());
        }
    }

    void MainWindow::UpdateConnectionStatus(bool connected)
    {
        if (connected)
        {
            ConnectionDot().Fill(SolidColorBrush(Windows::UI::ColorHelper::FromArgb(255, 46, 213, 115)));
            ConnectionText().Text(L"Band Connected");
        }
        else
        {
            ConnectionDot().Fill(SolidColorBrush(Windows::UI::ColorHelper::FromArgb(255, 255, 71, 87)));
            ConnectionText().Text(L"Band Disconnected");
        }
    }
}
