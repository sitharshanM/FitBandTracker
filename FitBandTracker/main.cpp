#include "pch.h"
#include "App.xaml.h"
#include <winrt/Microsoft.UI.Xaml.h>

extern "C" {
    int32_t __stdcall WINRT_CanUnloadNow() noexcept { return 0; }
    int32_t __stdcall WINRT_GetActivationFactory(void* classId, void** factory) noexcept { return 0x80040111; }
}

using namespace winrt;
using namespace winrt::Microsoft::UI::Xaml;

int __stdcall wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
    init_apartment(apartment_type::single_threaded);
    Application::Start([](auto&&) {
        make<winrt::FitBandTracker::implementation::App>();
    });
    return 0;
}
