#pragma once
#include <stdexcept>
#include <string>
#include <chrono> 
#include <stdio.h>
#include <IniReader/INIReader.h>
#include <glm/glm.hpp>
#include <vector>
#include <memory>
#include <Renderer/Camera.h>
#include <glm/gtc/constants.hpp>

using namespace std;
namespace scraphat::render::vulkan
{

    /*
    Camera settings class:
    reads the Camera attributes from the INIReader object..
    */
    class CameraSettings
    {
    public:
        float positionX, positionY, positionZ, targetX, targetY, targetZ, fov, nearPlane, farPlane;

        const string SETTING_NAME = "camera";

        const string CAMERA_PARAMS[9] = { "positionx", "positiony", "positionz", "targetx", "targety", "targetz",
                                "fov", "nearplane", "farplane"};

        enum CAMERA_PARAMS_ENUM {
            POSITION_X, POSITION_Y, POSITION_Z, TARGET_X, TARGET_Y, TARGET_Z,
            FOV, NEAR_PLANE, FAR_PLANE
        };

        CameraSettings();

        void read(INIReader& iniReader);
    };

}