#pragma once
#include <stdexcept>
#include <string>
#include <chrono>
#include <stdio.h>
#include "IniReader/INIReader.h"
#include <glm/glm.hpp>
#include "Mesh/mesh_enums.h"
#include <memory>
#include <vector>

using namespace std;
namespace scraphat::render::vulkan
{
    /*
    System Settings class:
    reads the general settings from the INIReader object..
    int lightnumber -> amount of lights
    int windowwidth -> window width size
    int windowheight -> window height size
    float attenuationa -> attenuation A
    float attenuationb -> attenuation B
    float exposure -> exposure
    float ambientIntensity -> ambient intensity
    float backgroundr -> background R color
    float backgroundg -> background G color
    float backgroundg -> background B color
    float backgrounda -> background A color
    string samplertype -> "PCF" or "POISSON"
    int samplersize -> sampler size for SM
    float poissonradius -> poisson radius for POISSON sampling
    int shadowmapres -> shadow map resolution (squared shadow mapping)
    float tensionmin
    float tensionhalf
    float tensionmax
    string meshtype -> "INDEXED" or "EXTENDED_NOT_INDEXED"
    int hardwaredevice -> DEPRECATED FOR VULKAN
    float exposurev2 -> exposure for models version 2
    int jpg_quality -> percentage of quality of exported JPG
    bool ibl_enable -> enable IBL (throws exception if IBL folder is not in working path) or disable it (render PBR)
    */
    class Settings
    {
    public:
        const string SETTING_NAME = "settings";
        enum SETTINGS_ENUM {
            LIGHT_NUMBER, WINDOW_WIDTH, WINDOW_HEIGHT, ATTENUATION_A, ATTENUATION_B,
            EXPOSURE, AMBIENT_INTENSITY, BACKGROUND_R, BACKGROUND_G, BACKGROUND_B,
            BACKGROUND_A, SAMPLER_TYPE, SAMPLER_SIZE, POISSON_RADIUS, SHADOW_MAP_RESOLUTION, TENSION_MIN, TENSION_HALF, TENSION_MAX,
            MESH, HARDWARE_DEVICE, EXPOSURE_V2, JPG_QUALITY, IBL_ENABLE, SKY_BOX_ENABLE, SHADOW_CATCHER_ENABLE, BACKGROUND_IMAGE_SIZE, BACKGROUND_IMAGE
        };

        const string SETTINGS[27] = { "lightnumber", "windowwidth", "windowheight", "attenuationa", "attenuationb",
                                    "exposure", "ambientIntensity", "backgroundr", "backgroundg", "backgroundb",
                                    "backgrounda", "samplertype", "samplersize","poissonradius", "shadowmapres",
                                    "tensionmin", "tensionhalf", "tensionmax", "meshtype", "hardwaredevice",
                                    "exposurev2","jpg_quality", "ibl_enable", "sky_box_enable", "shadow_catcher_enable",
                                    "backgroundimagesize","backgroundimage"};

        int lightNumber = 1;
        int windowWidth = 800;
        int windowHeight = 600;
        float attenuationA = 0;
        float attenuationB = 0;
        float exposure = 15;
        float exposureV2 = 60;
        float ambientIntensity = 0.15;
        glm::vec4 background = glm::vec4(1,1,1,1);
        string samplerType;
        int samplerSize;
        float poissonRadius;
        int shadowMapResolution;
        float tensionMin;
        float tensionHalf;
        float tensionMax;
        string hardwaredevice;
        int jpgQuality;
        bool iblEnable = false;
        bool skyBoxEnable = false;
        bool shadowCatcherEnable = false;

        //could be:
        //EXTENDED
        //INDEXED
        MESH_TYPE meshType = MESH_TYPE::EXTENDED_NO_INDEXED;

        int backgroundImageSize;
        //to store the background images
        shared_ptr<vector<string>> backgroundImages;

        void read(INIReader& iniReader);

    };

}
