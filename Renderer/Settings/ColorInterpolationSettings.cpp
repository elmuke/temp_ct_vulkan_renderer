#include "ColorInterpolationSettings.h"
#include "Utils/ColorConversion.h"

namespace scraphat::render::vulkan
{

		ColorInterpolationSettings::ColorInterpolationSettings()
		{
		}

		void ColorInterpolationSettings::read(INIReader& reader)
		{

			size = (int)reader.GetInteger(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::MEDIAN_FILTER_SIZE], 3);
			//SQUARED
			//POISSON
			string typeStr = (string)reader.GetString(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::MEDIAN_FILTER_TYPE], "SQUARED");

			if (typeStr == "SQUARED")
				medianType = MEDIAN_FILTER_TYPE_DEFS::MEDIAN_MULTIPASS_SQUARED;
			else
				medianType = MEDIAN_FILTER_TYPE_DEFS::MEDIAN_POISSON;

			colorSize = (int)reader.GetInteger(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::COLORSIZE], 3);
			colors.resize(colorSize);
			for (int i = 0; i < colorSize; i++)
			{
				string color = (string)reader.GetString(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::COLORSTOP] + to_string(i), "0,0,1");
				glm::vec3 value = StringUtils::parseColor(color);

				float tension = (float)reader.GetReal(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::VALUESTOP] + to_string(i), 1);
                colors[i] = {tension,value.x, value.y, value.z};

                ColorConversion::convertSRGBtoRGB(colors.at(i).color, 2.2f);
			}
			highContrastFactor = (float)reader.GetReal(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::CONTRAST_FACTOR], 1);
			highContrastEnabled = (bool)reader.GetBoolean(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::CONTRAST_ENABLED], true);
			
			medianEnabled = (bool)reader.GetBoolean(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::MEDIAN_ENABLED], true);
			medianPoissonRadius = (float)reader.GetReal(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::MEDIAN_POISSON_RADIUS], 1);
			
			string hcColor = (string)reader.GetString(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::PBR_DIFFUSE_COLOR], "0.5,0.5,0.5");
			overlayFactor = (float)reader.GetReal(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::OVERLAY_FACTOR], 1);

			gaussEnabled = (bool)reader.GetBoolean(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::GAUSS_ENABLED], true);
			gaussRho = (float)reader.GetReal(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::GAUSS_RHO], 3.0f);
			gaussSize = (int)reader.GetInteger(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::GAUSS_SIZE], 16);

			discreteEnabled = (bool)reader.GetBoolean(SETTING_NAME, CI_SETTINGS[MEDIAN_ENUM::DISCRETE_ENABLED], true);

            glm::vec3 color = StringUtils::parseColor(hcColor);
			pbrDiffuseBaseColor.x = color.x;
			pbrDiffuseBaseColor.y = color.y;
			pbrDiffuseBaseColor.z = color.z;
			pbrDiffuseBaseColor.w = 1;
		}


}