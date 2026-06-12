#include "pch.h"
#include "App.xaml.h"
#include "MainWindow.xaml.h"

#if __has_include("App.g.cpp")
#include "App.g.cpp"
#endif

#include "Services/DatabaseService.h"
#include "Helpers/DataGenerator.h"

using namespace winrt;
using namespace winrt::Microsoft::UI::Xaml;

namespace winrt::FitBandTracker::implementation
{
    App::App()
    {
        InitializeComponent();

#if defined _DEBUG && !defined DISABLE_XAML_GENERATED_BREAK_ON_UNHANDLED_EXCEPTION
        UnhandledException([this](IInspectable const&, UnhandledExceptionEventArgs const& e)
        {
            auto errorMessage = e.Message();
            FILE* f;
            if (fopen_s(&f, "C:\\Users\\trija\\.gemini\\antigravity\\scratch\\FitBandTracker\\crash.txt", "w") == 0) {
                fwprintf(f, L"Crash: %s\n", errorMessage.c_str());
                fclose(f);
            }
            if (IsDebuggerPresent())
            {
                __debugbreak();
            }
        });
#endif
    }

    void App::OnLaunched([[maybe_unused]] LaunchActivatedEventArgs const& e)
    {
        // Initialize database and seed sample data on first launch
        try
        {
            auto& db = ::FitBandTracker::Services::DatabaseService::GetInstance();
            db.Initialize();

            // Check if this is first launch (no user profile exists with a custom name)
            auto profile = db.GetUserProfile();
            if (profile.name == "User")
            {
                // Seed with sample data for demo
                ::FitBandTracker::Helpers::DataGenerator::SeedDatabase(db);
            }
        }
        catch (...)
        {
            // Database init failure shouldn't crash the app
            OutputDebugStringW(L"[FitBandTracker] Warning: Database initialization failed.\n");
        }

        m_window = make<MainWindow>();
        m_window.Activate();
    }
}

extern "C" {
    int32_t __stdcall WINRT_CanUnloadNow() noexcept { return 0; }
    int32_t __stdcall WINRT_GetActivationFactory(void* classId, void** factory) noexcept { return 0x80040111; }
}

int __stdcall wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
    {
        void (WINAPI *pfnXamlCheckProcessRequirements)();
        auto module = ::LoadLibrary(L"Microsoft.ui.xaml.dll");
        if (module)
        {
            pfnXamlCheckProcessRequirements = reinterpret_cast<decltype(pfnXamlCheckProcessRequirements)>(GetProcAddress(module, "XamlCheckProcessRequirements"));
            if (pfnXamlCheckProcessRequirements)
            {
                (*pfnXamlCheckProcessRequirements)();
            }
            ::FreeLibrary(module);
        }
    }

    winrt::init_apartment(winrt::apartment_type::single_threaded);
    ::winrt::Microsoft::UI::Xaml::Application::Start(
        [](auto&&)
        {
            ::winrt::make<::winrt::FitBandTracker::implementation::App>();
        });

    return 0;
}
