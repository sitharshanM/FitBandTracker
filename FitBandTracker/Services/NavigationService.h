#pragma once
#include "pch.h"

namespace FitBandTracker::Services
{
    class NavigationService
    {
    public:
        static NavigationService& GetInstance()
        {
            static NavigationService instance;
            return instance;
        }

        void SetFrame(winrt::Microsoft::UI::Xaml::Controls::Frame const& frame)
        {
            m_frame = frame;
        }

        bool CanGoBack() const
        {
            return m_frame && m_frame.CanGoBack();
        }

        void GoBack()
        {
            if (CanGoBack()) m_frame.GoBack();
        }

    private:
        NavigationService() = default;
        winrt::Microsoft::UI::Xaml::Controls::Frame m_frame{ nullptr };
    };
}
