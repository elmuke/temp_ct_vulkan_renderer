#include "CameraSettings.h"

namespace scraphat::render::vulkan
{
    CameraSettings::CameraSettings()
    {

    }

    void CameraSettings::read(INIReader& reader)
    {
        //reading camera section
        //position
        positionX = (float)reader.GetReal(SETTING_NAME, CAMERA_PARAMS[CAMERA_PARAMS_ENUM::POSITION_X], 0);
        positionY = (float)reader.GetReal(SETTING_NAME, CAMERA_PARAMS[CAMERA_PARAMS_ENUM::POSITION_Y], 1);
        positionZ = (float)reader.GetReal(SETTING_NAME, CAMERA_PARAMS[CAMERA_PARAMS_ENUM::POSITION_Z], 1);

        //target
        targetX = (float)reader.GetReal(SETTING_NAME, CAMERA_PARAMS[CAMERA_PARAMS_ENUM::TARGET_X], 0);
        targetY = (float)reader.GetReal(SETTING_NAME, CAMERA_PARAMS[CAMERA_PARAMS_ENUM::TARGET_Y], 1);
        targetZ = (float)reader.GetReal(SETTING_NAME, CAMERA_PARAMS[CAMERA_PARAMS_ENUM::TARGET_Z], 0);

        fov = (float)reader.GetReal(SETTING_NAME, CAMERA_PARAMS[CAMERA_PARAMS_ENUM::FOV], glm::pi<float>()/ 3);
        nearPlane = (float)reader.GetReal(SETTING_NAME, CAMERA_PARAMS[CAMERA_PARAMS_ENUM::NEAR_PLANE], 0.001);
        farPlane = (float)reader.GetReal(SETTING_NAME, CAMERA_PARAMS[CAMERA_PARAMS_ENUM::FAR_PLANE], 10);
    }
}

