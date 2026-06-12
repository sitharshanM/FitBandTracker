#pragma once
#include "pch.h"

namespace FitBandTracker::ViewModels
{
    struct RelayCommand : winrt::implements<RelayCommand, winrt::Microsoft::UI::Xaml::Input::ICommand>
    {
        RelayCommand(std::function<void()> execute, std::function<bool()> canExecute = nullptr)
            : m_execute(std::move(execute))
            , m_canExecute(std::move(canExecute))
        {
        }

        winrt::event_token CanExecuteChanged(winrt::Windows::Foundation::EventHandler<winrt::Windows::Foundation::IInspectable> const& handler)
        {
            return m_canExecuteChanged.add(handler);
        }

        void CanExecuteChanged(winrt::event_token const& token) noexcept
        {
            m_canExecuteChanged.remove(token);
        }

        bool CanExecute([[maybe_unused]] winrt::Windows::Foundation::IInspectable const& parameter) const
        {
            return m_canExecute ? m_canExecute() : true;
        }

        void Execute([[maybe_unused]] winrt::Windows::Foundation::IInspectable const& parameter) const
        {
            if (m_execute)
            {
                m_execute();
            }
        }

        void RaiseCanExecuteChanged()
        {
            m_canExecuteChanged(*this, nullptr);
        }

    private:
        std::function<void()> m_execute;
        std::function<bool()> m_canExecute;
        winrt::event<winrt::Windows::Foundation::EventHandler<winrt::Windows::Foundation::IInspectable>> m_canExecuteChanged;
    };
}
