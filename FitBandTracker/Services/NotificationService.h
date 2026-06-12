#pragma once
#include "pch.h"

namespace FitBandTracker::Services
{
    class NotificationService
    {
    public:
        static void ShowGoalReached(const std::wstring& goalName)
        {
            // Toast notifications require AppNotificationManager (Windows App SDK)
            // For now, use OutputDebugString as a placeholder
            std::wstring msg = L"[FitBandTracker] 🎉 Goal Reached: " + goalName + L"\n";
            OutputDebugStringW(msg.c_str());
        }

        static void ShowDailySummary(int steps, int calories, int activeMin)
        {
            std::wstring msg = L"[FitBandTracker] Daily Summary: " +
                std::to_wstring(steps) + L" steps, " +
                std::to_wstring(calories) + L" cal, " +
                std::to_wstring(activeMin) + L" active min\n";
            OutputDebugStringW(msg.c_str());
        }
    };
}
