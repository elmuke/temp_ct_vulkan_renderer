#include "Settings.h"
//#include <bits/stdc++.h>
#include <limits>

namespace scraphat::render::vulkan
{

		void Settings::read(INIReader& reader)
		{
			//reading settings section
			lightNumber = reader.GetInteger(SETTING_NAME, SETTINGS[SETTINGS_ENUM::LIGHT_NUMBER], 0);
			windowWidth = reader.GetInteger(SETTING_NAME, SETTINGS[SETTINGS_ENUM::WINDOW_WIDTH], 1024);
			windowHeight = reader.GetInteger(SETTING_NAME, SETTINGS[SETTINGS_ENUM::WINDOW_HEIGHT], 768);
			attenuationA = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::ATTENUATION_A], 0);
			attenuationB = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::ATTENUATION_B], 0.2);
			exposure = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::EXPOSURE], 5);
			ambientIntensity = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::AMBIENT_INTENSITY], 0.0f);
			background.x = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::BACKGROUND_R], 1.0f);
			background.y = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::BACKGROUND_G], 1.0f);
			background.z = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::BACKGROUND_B], 1.0f);
			background.w = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::BACKGROUND_A], 0.0f);
			samplerType = (string)reader.GetString(SETTING_NAME, SETTINGS[SETTINGS_ENUM::SAMPLER_TYPE], "PCF");
			samplerSize = (int)reader.GetInteger(SETTING_NAME, SETTINGS[SETTINGS_ENUM::SAMPLER_SIZE], 2);
			poissonRadius = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::POISSON_RADIUS], 0.0001);
			shadowMapResolution = (int)reader.GetInteger(SETTING_NAME, SETTINGS[SETTINGS_ENUM::SHADOW_MAP_RESOLUTION], 1024);
			exposureV2 = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::EXPOSURE_V2], 1);
			jpgQuality = reader.GetInteger(SETTING_NAME, SETTINGS[SETTINGS_ENUM::JPG_QUALITY], 85);

			tensionMin = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::TENSION_MIN], -1);
			tensionHalf = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::TENSION_HALF], 0);
			tensionMax = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::TENSION_MAX], 1);

			if (tensionMin == std::numeric_limits<int>::max())
				tensionMin = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::TENSION_MIN], -1);
			else
				tensionMin = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::TENSION_MIN], tensionMin);

			if (tensionHalf == std::numeric_limits<int>::max())
				tensionHalf = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::TENSION_HALF], 0);
			else
				tensionHalf = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::TENSION_HALF], tensionHalf);

			if (tensionMax == std::numeric_limits<int>::max())
				tensionMax = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::TENSION_MAX], 1);
			else
				tensionMax = (float)reader.GetReal(SETTING_NAME, SETTINGS[SETTINGS_ENUM::TENSION_MAX], tensionMax);

			string defaultMT = meshType == MESH_TYPE::EXTENDED_NO_INDEXED ? "EXTENDED" : "INDEXED";
			
			string meshT = (string)reader.GetString(SETTING_NAME, SETTINGS[SETTINGS_ENUM::MESH], defaultMT);
			
			if (meshT == "INDEXED")
				meshType = MESH_TYPE::INDEXED_MESH;
			else
				meshType = MESH_TYPE::EXTENDED_NO_INDEXED;

            iblEnable = (bool)reader.GetBoolean(SETTING_NAME, SETTINGS[SETTINGS_ENUM::IBL_ENABLE], false);

            skyBoxEnable = (bool)reader.GetBoolean(SETTING_NAME, SETTINGS[SETTINGS_ENUM::SKY_BOX_ENABLE], false);

            shadowCatcherEnable = (bool)reader.GetBoolean(SETTING_NAME, SETTINGS[SETTINGS_ENUM::SHADOW_CATCHER_ENABLE], false);

            hardwaredevice = reader.GetString(SETTING_NAME, SETTINGS[SETTINGS_ENUM::HARDWARE_DEVICE], "Intel");

            //read the background images
            backgroundImageSize = reader.GetInteger(SETTING_NAME, SETTINGS[SETTINGS_ENUM::BACKGROUND_IMAGE_SIZE], 0);
            if (backgroundImageSize > 0)
            {
                backgroundImages = make_shared<vector<string>>();
                for (int i = 0; i < backgroundImageSize; ++i)
                {
                    string backgroundi = SETTINGS[SETTINGS_ENUM::BACKGROUND_IMAGE] + to_string(i);

                    string backgroundImagePath = (string)reader.GetString(SETTING_NAME, backgroundi, "");
                    backgroundImages->push_back(backgroundImagePath);
                }
            }
		}

}