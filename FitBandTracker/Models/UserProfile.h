#pragma once

#include <string>

namespace FitBandTracker::Models
{
    enum class Gender
    {
        Male,
        Female,
        Other
    };

    struct UserProfile
    {
        std::string name{ "User" };
        int age{ 25 };
        double weight_kg{ 70.0 };
        double height_cm{ 170.0 };
        Gender gender{ Gender::Male };
        int resting_heart_rate{ 70 };

        double GetBMI() const
        {
            if (height_cm <= 0.0) return 0.0;
            double height_m = height_cm / 100.0;
            return weight_kg / (height_m * height_m);
        }

        int GetMaxHeartRate() const
        {
            // Standard formula: 220 - age
            return 220 - age;
        }

        int GetFatBurnZoneMin() const
        {
            return static_cast<int>(GetMaxHeartRate() * 0.50);
        }

        int GetFatBurnZoneMax() const
        {
            return static_cast<int>(GetMaxHeartRate() * 0.70);
        }

        int GetCardioZoneMin() const
        {
            return static_cast<int>(GetMaxHeartRate() * 0.70);
        }

        int GetCardioZoneMax() const
        {
            return static_cast<int>(GetMaxHeartRate() * 0.85);
        }

        int GetPeakZoneMin() const
        {
            return static_cast<int>(GetMaxHeartRate() * 0.85);
        }
    };

    inline std::string GenderToString(Gender gender)
    {
        switch (gender)
        {
        case Gender::Male:   return "Male";
        case Gender::Female: return "Female";
        case Gender::Other:  return "Other";
        default:             return "Unknown";
        }
    }

    inline Gender StringToGender(const std::string& str)
    {
        if (str == "Male")   return Gender::Male;
        if (str == "Female") return Gender::Female;
        if (str == "Other")  return Gender::Other;
        return Gender::Male; // Default fallback
    }

    inline std::wstring GenderToWString(Gender gender)
    {
        switch (gender)
        {
        case Gender::Male:   return L"Male";
        case Gender::Female: return L"Female";
        case Gender::Other:  return L"Other";
        default:             return L"Unknown";
        }
    }
}
