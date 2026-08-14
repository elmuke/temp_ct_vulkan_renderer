#pragma once
#include <memory>
#include <string>
#include <vector>
#include "ImageExportEnums.h"
#include <vulkan/vulkan.hpp>
#include <Factory/VKFactory.h>
#include <Core/Globals.h>
#include <spdlog/spdlog.h>
#include "RecordedImageExport.h"

using namespace std;

namespace scraphat::render::vulkan::image
{
    class ImageExport
    {
    public:
        ImageExport();

        ImageExport(shared_ptr<Globals> globals);
        void setLogger(shared_ptr<spdlog::logger> log);

        void setFilename(string filename);

        void setImageExport(IMAGE_EXPORT type);
        void setTexture(shared_ptr<RecordedImageExport> texture);
        shared_ptr<RecordedImageExport> getTexture();
        //need to be called after finish to read from texture
        void unmapResources();

        //return an error code:
        //0 correct
        // >0 incorrect..
        virtual int save() = 0;

    protected:

        //VK resources
        shared_ptr<Globals> _globals = nullptr;

        //input texture
        shared_ptr<RecordedImageExport> _inputTexture = nullptr;

        unsigned char* _texturePtr;
        int _width, _height;
        vk::SubresourceLayout _subResourceLayout;

        //output filename
        string _filename="";

        //output image type
        IMAGE_EXPORT _exportImageType = IMAGE_EXPORT::IMAGE_PNG;

        void retrieveTextureAttr();

        shared_ptr<VKFactory> _factory = nullptr;
        shared_ptr<spdlog::logger> _logger;

    };
}