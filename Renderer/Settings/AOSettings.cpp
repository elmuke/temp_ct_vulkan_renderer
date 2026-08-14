#include "AOSettings.h"
namespace scraphat::render::vulkan
{
    void AOSettings::read(INIReader& reader)
    {
        //position
        kernelSize = (int)reader.GetInteger(SETTING_NAME, AO_PARAMS[AO_PARAMS_ENUM::KERNEL_SIZE], 128);
        radius = (float)reader.GetReal(SETTING_NAME, AO_PARAMS[AO_PARAMS_ENUM::RADIUS], 0.2);

        //hemisphere is default
        type = reader.GetString(SETTING_NAME, AO_PARAMS[AO_PARAMS_ENUM::TYPE], SSAO_MAP[0]);
    }
}
