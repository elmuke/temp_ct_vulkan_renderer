//
// Created by Enrique on 30/11/2021.
//

#ifndef VULKAN_RENDERER_TEXTURELIBRARYDESCRIPTORSET_H
#define VULKAN_RENDERER_TEXTURELIBRARYDESCRIPTORSET_H
#include "ITextureDescriptorSet.h"

namespace scraphat::render::vulkan
{
    class TextureLibraryDescriptorSet: public ITextureDescriptorSet
    {
        public:
            TextureLibraryDescriptorSet(shared_ptr<Globals> globals,
                    vk::DescriptorSet descSet,
                    vk::DescriptorSetLayout descSetLayout);

            void update();
    };
}

#endif //VULKAN_RENDERER_TEXTURELIBRARYDESCRIPTORSET_H
