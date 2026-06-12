FitBandTracker
A modern, high-performance Windows desktop application built with WinUI 3 and C++/WinRT for tracking, analyzing, and visualizing health and fitness metrics from fitness band devices.

Key Features
Personalized Dashboard: Monitor steps (with circular progress indicators), active calories, distance, active minutes, and real-time heart rate.
Heart Rate Zone Tracking: Classify readings into Resting, Fat Burn, Cardio, and Peak training zones.
Sleep Quality Analytics: Track sleep cycles, evaluate sleep quality scores, and review historical sleep duration logs.
Goal & Streak Management: Configure personal fitness goals (steps, calories, active time) and unlock achievements with streak tracking.
Interactive Visualization: Embedded interactive HTML5/JavaScript charts powered by WebView2 for analyzing step distribution and heart rate patterns.
Local Database Storage: Relies on a local SQLite database to securely persist history, user profiles, and workout logs.
Device Simulator: Built-in simulator to mock device connections and stream live biometric telemetry.
🛠️ Technology Stack
UI Framework: WinUI 3 (Windows App SDK)
Language: C++ (C++/WinRT)
Database: SQLite3
Charts / Visuals: HTML5, CSS3, JavaScript (rendered via Microsoft Edge WebView2)
Dependencies: NuGet Package Manager
⚙️ System Requirements
OS: Windows 10 (Version 1809 / Build 17763 or higher) or Windows 11
IDE: Visual Studio 2022 (with "Desktop development with C++" workload installed)
SDK: Windows App SDK workload & C++/WinRT Visual Studio extension
🖥️ Setup & Running Locally
1. Restore NuGet Packages
Before building, make sure dependencies are restored:

powershell
nuget restore FitBandTracker.sln
(Alternatively, right-click the solution in Visual Studio and select Restore NuGet Packages).

2. Open the Solution
Open FitBandTracker.sln using Visual Studio 2022.

3. Build and Launch
Set the Solution Configuration to Debug or Release.
Select your CPU architecture (e.g., x64).
Set FitBandTracker (Package) as the Startup Project.
Press F5 or click the Start button to run.

📁 Project Structure
text
FitBandTracker/
├── FitBandTracker.sln         # Visual Studio Solution file
├── FitBandTracker/
│   ├── Models/                # Data structures (FitnessData, SleepData, Profile)
│   ├── ViewModels/            # MVVM ViewModels coordinating UI data flow
│   ├── Views/                 # WinUI 3 Pages (Dashboard, Activity, Sleep, Goals)
│   ├── Services/              # Backend services (DatabaseService, SimulatorService)
│   ├── Charts/                # HTML/JS charts loaded into WebView2
│   ├── Themes/                # XAML style resources and custom palettes
│   ├── App.xaml               # Application entry configuration
│   └── MainWindow.xaml        # Main window frame container
└── .gitignore                 # Configured to exclude build logs and binaries
