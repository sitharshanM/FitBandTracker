#pragma once
#include "pch.h"

namespace FitBandTracker::ViewModels
{
    // Helper mixin for INotifyPropertyChanged support in ViewModels.
    // Usage: Each ViewModel stores an instance and delegates PropertyChanged through it.
    template<typename Derived>
    struct ViewModelHelper
    {
        winrt::event<winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler> m_propertyChanged;

        winrt::event_token PropertyChanged(winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventHandler const& handler)
        {
            return m_propertyChanged.add(handler);
        }

        void PropertyChanged(winrt::event_token const& token) noexcept
        {
            m_propertyChanged.remove(token);
        }

        void RaisePropertyChanged(winrt::hstring const& propertyName)
        {
            m_propertyChanged(
                static_cast<Derived&>(*this),
                winrt::Microsoft::UI::Xaml::Data::PropertyChangedEventArgs(propertyName));
        }

        template<typename T>
        bool SetProperty(T& storage, T const& value, winrt::hstring const& propertyName)
        {
            if (storage == value) return false;
            storage = value;
            RaisePropertyChanged(propertyName);
            return true;
        }

        // Overload for winrt::hstring
        bool SetProperty(winrt::hstring& storage, winrt::hstring const& value, winrt::hstring const& propertyName)
        {
            if (storage == value) return false;
            storage = value;
            RaisePropertyChanged(propertyName);
            return true;
        }
    };
}
