//
// Created by Enrique on 27/11/2021.
//

#ifndef VULKAN_RENDERER_TEMPORALTEXTUREDESCRIPTORSET_H
#define VULKAN_RENDERER_TEMPORALTEXTUREDESCRIPTORSET_H
#include <vulkan/vulkan.hpp>
#include <Core/Globals.h>
#include "ITextureDescriptorSet.h"

namespace scraphat::render::vulkan
{
    class TemporalTextureDescriptorSet: public ITextureDescriptorSet
    {
    public:
        TemporalTextureDescriptorSet(shared_ptr<Globals> globals,
                                vk::DescriptorSet descSet,
                                vk::DescriptorSetLayout descSetLayout);

        void update();
    };
}


#endif //VULKAN_RENDERER_TEMPORALTEXTUREDESCRIPTORSET_H
