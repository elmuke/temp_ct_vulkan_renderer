//
// Created by Enrique on 25/06/2021.
//

#include "ShadersReader.h"
namespace scraphat::render::vulkan
{
    ShadersReader::ShadersReader()
    {
    }

    shared_ptr<std::vector<uint32_t>> ShadersReader::read(std::string filename)
    {
        _filename = filename;
        std::ifstream file(_filename, std::ios::ate | std::ios::binary);

        if (!file.is_open())
        {
            throw std::runtime_error("failed to open file!");
        }

        size_t fileSize = (size_t) file.tellg();
        shared_ptr<std::vector<uint32_t>> buffer = make_shared<std::vector<uint32_t>>(fileSize / sizeof(uint32_t));

        file.seekg(0);
        file.read((char*)buffer->data(), fileSize);

        file.close();

        return buffer;
    }
}