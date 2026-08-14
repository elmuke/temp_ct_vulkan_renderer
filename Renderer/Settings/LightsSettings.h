#pragma once
#include <stdexcept>
#include <string>
#include <chrono>
#include <stdio.h>
#include "IniReader/INIReader.h"
#include <vector>
#include <memory>
#include <Renderer/Light.h>

using namespace std;

namespace scraphat::render::vulkan
{
    /*
    Lights settings class:
    reads the Lights attributes from the INIReader object..

    */
    class LightsSettings
    {
    private:
        Light::SVectorPtr _lights;
        int _numberLights;

    public:
        const string SETTING_NAME = "light";

        enum LIGHT_PARAMS_ENUM {
            POSITION_X, POSITION_Y, POSITION_Z, COLOR_R, COLOR_G, COLOR_B, COLOR_A,
            SPECULAR_COLOR_R, SPECULAR_COLOR_G, SPECULAR_COLOR_B, SPECULAR_COLOR_A, BIAS,
            SHADOW, LIGHT_SIZE, FOV, NEAR_PLANE, FAR_PLANE, TARGET_X, TARGET_Y, TARGET_Z
        };
        const string LIGHT_PARAMS[20] = { "positionx", "positiony", "positionz", "colorr", "colorg", "colorb", "colora",
                                        "specularcolorr", "specularcolorg", "specularcolorb", "specularcolora","bias",
                                        "shadow", "lightsize", "fov", "nearplane", "farPlane", "targetx", "targety, targetz" };

        LightsSettings();
        LightsSettings(int numberLights);

        Light::SVectorPtr getLights();
        void setLightNumber(int lightNumber);
        int getNumberOfLights();

        void read(INIReader& iniReader);

    };


}