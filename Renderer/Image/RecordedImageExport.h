//
// Created by Enrique on 12/01/2022.
//

#ifndef VULKAN_RENDERER_RECORDEDIMAGEEXPORT_H
#define VULKAN_RENDERER_RECORDEDIMAGEEXPORT_H
#include <Def/AllocatedStructs.h>
#include <memory>
#include <vulkan/vulkan.hpp>
using namespace std;

namespace scraphat::render::vulkan
{
    class RecordedImageExport
    {
    public:
        RecordedImageExport(shared_ptr<AllocatedImage> image,
                            vk::Format swapChainFormat,
                            bool supportBlit = false);

        shared_ptr<AllocatedImage> image;
        bool supportBLit = false;
        vk::Format swapChainFormat;
    };
}


#endif //VULKAN_RENDERER_RECORDEDIMAGEEXPORT_H
