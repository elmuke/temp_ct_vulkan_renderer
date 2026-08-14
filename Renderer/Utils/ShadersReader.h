//
// Created by Enrique on 25/06/2021.
//

#ifndef VULKAN_RENDERER_SHADERSREADER_H
#define VULKAN_RENDERER_SHADERSREADER_H
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <memory>
using namespace std;

namespace scraphat::render::vulkan
{
    class ShadersReader
    {
    public:
        ShadersReader();

        shared_ptr<vector<uint32_t>> read(std::string filename);

    private:
        std::string _filename;

    };
}

#endif //VULKAN_RENDERER_SHADERSREADER_H
