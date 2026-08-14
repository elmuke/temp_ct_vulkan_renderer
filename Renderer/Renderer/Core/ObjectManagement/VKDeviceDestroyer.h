//
// Created by Enrique on 15/02/2022.
//

#ifndef VULKAN_RENDERER_VKDEVICEDESTROYER_H
#define VULKAN_RENDERER_VKDEVICEDESTROYER_H
#include "VKObjectDestroyerBase.h"
namespace scraphat::render::vulkan
{
    class VKDeviceDestroyer: public VKObjectDestroyerBase
    {
    public:
        VKDeviceDestroyer(vk::Device device):
            VKObjectDestroyerBase(device)
        {}

        void destroy()
        {
            _device.destroy();
        }
    };
}
#endif //VULKAN_RENDERER_VKDEVICEDESTROYER_H
