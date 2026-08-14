//
// Created by Enrique on 15/02/2022.
//

#ifndef VULKAN_RENDERER_VKOBJECTDESTROYERBASE_H
#define VULKAN_RENDERER_VKOBJECTDESTROYERBASE_H
#include <vulkan/vulkan.hpp>
#include "ObjectDestroyerBase.h"
using namespace std;

namespace scraphat::render::vulkan
{
    class VKObjectDestroyerBase: public ObjectDestroyerBase
    {
    public:
        VKObjectDestroyerBase(vk::Device device)
        {
            _device = device;
        }

    protected:
        vk::Device _device;
    };
}
#endif //VULKAN_RENDERER_VKOBJECTDESTROYERBASE_H
