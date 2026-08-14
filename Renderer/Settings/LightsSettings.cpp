#include "LightsSettings.h"
namespace scraphat::render::vulkan
{

		LightsSettings::LightsSettings()
		{
			_lights = make_shared<vector<Light::SPtr>>();
		}

		LightsSettings::LightsSettings(int numberLights)
		{
			_numberLights = numberLights;
			_lights = make_shared<vector<Light::SPtr>>();
			_lights->reserve(_numberLights);
		}

		Light::SVectorPtr LightsSettings::getLights()
		{
			return _lights;
		}

		int LightsSettings::getNumberOfLights()
		{
			return _numberLights;
		}

		void LightsSettings::setLightNumber(int lightNumber)
		{
			_numberLights = lightNumber;
			_lights->reserve(_numberLights);
		}

		void LightsSettings::read(INIReader& reader)
		{
            //remove old lights
            _lights->clear();
			//lights reading
			float r, g, b, a, bias, lSize, fov, nearPlane, farPlane, x, y, z, targetx, targety, targetz;
			bool shadow = true;
			for (int i = 0; i < _numberLights; i++)
			{
				string lightName = SETTING_NAME + to_string(i);
				Light::SPtr light = make_shared<Light>();

				x = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::POSITION_X], 0);
				y = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::POSITION_Y], 1.5);
				z = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::POSITION_Z], 1.0);
				light->setPosition(x, y, z);

				fov = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::FOV], glm::pi<float>() / 3);
				nearPlane = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::NEAR_PLANE], 0.1f);
				farPlane = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::FAR_PLANE], 10.0f);

				light->setShadowParams(fov, nearPlane, farPlane);

				r = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::COLOR_R], 1.0);
				g = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::COLOR_G], 1.0);
				b = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::COLOR_B], 1.0);
				a = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::COLOR_A], 1.0);
				light->setColor(r, g, b, a);

				r = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::SPECULAR_COLOR_R], 1.0);
				g = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::SPECULAR_COLOR_G], 1.0);
				b = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::SPECULAR_COLOR_B], 1.0);
				a = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::SPECULAR_COLOR_A], 1.0);
				light->setSpecularColor(r, g, b, a);

				bias = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::BIAS], 0.0005);
				shadow = (bool)reader.GetBoolean(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::SHADOW], true);
				lSize = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::LIGHT_SIZE], 0.10f);

				targetx = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::TARGET_X], -1000.0f);
				targety = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::TARGET_Y], -1000.0f);
				targetz = (float)reader.GetReal(lightName, LIGHT_PARAMS[LIGHT_PARAMS_ENUM::TARGET_Z], -1000.0f);

				light->setTarget(glm::vec3(targetx, targety, targetz));
				light->setBias(bias);
				light->setGenerateShadow(shadow);
				light->setLightSize(lSize);

				_lights->push_back(light);
			}
		}

}