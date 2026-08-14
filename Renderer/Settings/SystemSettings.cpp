#include "SystemSettings.h"
namespace scraphat::render::vulkan
{
		SystemSettings::SystemSettings()
        {
            _settings = make_shared<Settings>();
            _aoSettings = make_shared<AOSettings>();
            _lightsSettings = make_shared<LightsSettings>();
            _cameraSettings = make_shared<CameraSettings>();
            _medianSettings = make_shared<ColorInterpolationSettings>();
        }

		void SystemSettings::readAll(INIReader& reader)
		{
			_settings->read(reader);

			_cameraSettings->read(reader);

			_aoSettings->read(reader);

			_lightsSettings->setLightNumber(_settings->lightNumber);
			_lightsSettings->read(reader);

			_medianSettings->read(reader);
		}

		shared_ptr<Settings> SystemSettings::getSettings()
		{
			return _settings;
		}
		shared_ptr<LightsSettings> SystemSettings::getLightSettings()
		{
			return _lightsSettings;
		}

		shared_ptr<CameraSettings> SystemSettings::getCameraSettings()
		{
			return _cameraSettings;
		}
		
		shared_ptr<AOSettings> SystemSettings::getAOSettings()
		{
			if (_aoSettings == nullptr)
				_aoSettings = make_shared<AOSettings>();
			return _aoSettings;
		}
		
		shared_ptr<ColorInterpolationSettings> SystemSettings::getColorInterpolationSettings()
		{
			if (_medianSettings == nullptr)
				_medianSettings = make_shared<ColorInterpolationSettings>();
			return _medianSettings;
		}

}