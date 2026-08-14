#pragma once
#include <stdexcept>
#include <string>
#include <chrono>
#include <stdio.h>
#include <IniReader/INIReader.h>
#include <Def/const.h>
#include <vector>
#include <memory>
#include <Def/SSAO_TYPE.h>

using namespace std;

namespace scraphat::render::vulkan
{
    /*
    AO settings class:
    reads the AO attributes from the INIReader object..
    */
    class AOSettings
    {
    public:
        const string SETTING_NAME = "ao";
        const string AO_PARAMS[3] = { "type", "radius", "kernelsize" };
        enum AO_PARAMS_ENUM { TYPE, RADIUS, KERNEL_SIZE };

        string type = "HEMISPHERE_SSAO";
        float radius = 0.2f;
        int kernelSize = 128;

        void read(INIReader& iniReader);
    };
}


