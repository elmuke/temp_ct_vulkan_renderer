//
// Created by Enrique on 26/11/2021.
//

#ifndef VULKAN_RENDERER_PBRTEXTUREDESCRIPTORSET_H
#define VULKAN_RENDERER_PBRTEXTUREDESCRIPTORSET_H
#include "ITextureDescriptorSet.h"
#include <unordered_map>
using namespace std;

namespace scraphat::render::vulkan
{
    class PBRTextureDescriptorSet : public ITextureDescriptorSet
    {
    public:
        PBRTextureDescriptorSet(shared_ptr<Globals> globals,
                              vk::DescriptorSet descSet,
                              vk::DescriptorSetLayout descSetLayout);

        void update();


    };
}

#endif //VULKAN_RENDERER_PBRTEXTUREDESCRIPTORSET_H
