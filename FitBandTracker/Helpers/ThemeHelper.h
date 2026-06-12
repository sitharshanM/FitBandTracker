#pragma once
#include "pch.h"

namespace FitBandTracker::Helpers
{
    class ThemeHelper
    {
    public:
        // Apply a theme to the root FrameworkElement of the given window content.
        static void SetTheme(winrt::Microsoft::UI::Xaml::ElementTheme theme)
        {
            s_currentTheme = theme;
            ApplyToRootElement();
        }

        // Get the currently applied theme.
        static winrt::Microsoft::UI::Xaml::ElementTheme GetCurrentTheme()
        {
            return s_currentTheme;
        }

        // Toggle between Light and Dark themes.
        static void ToggleTheme()
        {
            if (s_currentTheme == winrt::Microsoft::UI::Xaml::ElementTheme::Dark)
            {
                SetTheme(winrt::Microsoft::UI::Xaml::ElementTheme::Light);
            }
            else
            {
                SetTheme(winrt::Microsoft::UI::Xaml::ElementTheme::Dark);
            }
        }

        // Check if the current theme is dark.
        static bool IsDarkMode()
        {
            return s_currentTheme == winrt::Microsoft::UI::Xaml::ElementTheme::Dark;
        }

        // Store the root element reference (call once from MainWindow initialization).
        static void SetRootElement(winrt::Microsoft::UI::Xaml::FrameworkElement const& root)
        {
            s_rootElement = root;
        }

    private:
        static void ApplyToRootElement()
        {
            if (s_rootElement)
            {
                s_rootElement.RequestedTheme(s_currentTheme);
            }
            else
            {
                OutputDebugStringW(L"ThemeHelper: Root element not set. Call SetRootElement() first.\n");
            }
        }

        // Static state
        inline static winrt::Microsoft::UI::Xaml::ElementTheme s_currentTheme =
            winrt::Microsoft::UI::Xaml::ElementTheme::Dark;

        inline static winrt::Microsoft::UI::Xaml::FrameworkElement s_rootElement{ nullptr };
    };
}
