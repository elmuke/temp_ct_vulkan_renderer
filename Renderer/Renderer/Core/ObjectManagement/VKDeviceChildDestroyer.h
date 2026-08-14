//
// Created by Enrique on 15/02/2022.
//

#ifndef VULKAN_RENDERER_VKDEVICECHILDDESTROYER_H
#define VULKAN_RENDERER_VKDEVICECHILDDESTROYER_H
#include "VKObjectDestroyerBase.h"

namespace scraphat::render::vulkan
{
    template<typename T>
    class VKDeviceChildDestroyer: public VKObjectDestroyerBase
    {
    public:
        VKDeviceChildDestroyer(vk::Device device, T object);

        void destroy();

    protected:
        T _object;
    };

}

#include "VKDeviceChildDestroyerImpl.h"

#endif //VULKAN_RENDERER_VKDEVICECHILDDESTROYER_H
