#pragma once
#include <Settings/AOSettings.h>
#include <Settings/CameraSettings.h>
#include <Settings/LightsSettings.h>
#include <Settings/Settings.h>
#include <IniReader/INIReader.h>
#include <Settings/ColorInterpolationSettings.h>

namespace scraphat::render::vulkan
{
    /*
    Class to save all system settings
    */
    class SystemSettings
    {
        //ao settings
        shared_ptr<AOSettings> _aoSettings = nullptr;

        //camera settings
        shared_ptr<CameraSettings> _cameraSettings = nullptr;

        //light settings
        shared_ptr<LightsSettings> _lightsSettings = nullptr;

        //general settings
        shared_ptr<Settings> _settings = nullptr;

        shared_ptr<ColorInterpolationSettings> _medianSettings = nullptr;
    public:
        SystemSettings();
        void readAll(INIReader& iniReader);

        shared_ptr<Settings> getSettings();
        shared_ptr<LightsSettings> getLightSettings();
        shared_ptr<CameraSettings> getCameraSettings();
        shared_ptr<AOSettings> getAOSettings();
        shared_ptr<ColorInterpolationSettings> getColorInterpolationSettings();
    };
}
