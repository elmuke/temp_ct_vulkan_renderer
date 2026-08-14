//
// Created by Enrique on 11/04/2022.
//

#ifndef VULKAN_RENDERER_CUBEBOXDESCRIPTORSET_H
#define VULKAN_RENDERER_CUBEBOXDESCRIPTORSET_H

#include <vulkan/vulkan.hpp>
#include <Core/Globals.h>
#include "ITextureDescriptorSet.h"

namespace scraphat::render::vulkan
{
    class CubeBoxDescriptorSet: public ITextureDescriptorSet
    {
    public:
        CubeBoxDescriptorSet(shared_ptr<Globals> globals,
                                     vk::DescriptorSet descSet,
                                     vk::DescriptorSetLayout descSetLayout);

        void update();
    };
}


#endif //VULKAN_RENDERER_CUBEBOXDESCRIPTORSET_H
