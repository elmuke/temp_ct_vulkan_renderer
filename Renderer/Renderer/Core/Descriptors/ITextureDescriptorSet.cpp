//
// Created by Enrique on 26/11/2021.
//

#include "ITextureDescriptorSet.h"

namespace scraphat::render::vulkan
{
    ITextureDescriptorSet::ITextureDescriptorSet(shared_ptr<Globals> globals, vk::DescriptorSet descSet, vk::DescriptorSetLayout descSetLayout):
            IDescriptorSet(globals, descSet, descSetLayout)
    {
    }

    void ITextureDescriptorSet::setSampler(int descIdx, vk::Sampler sampler)
    {
        vk::DescriptorImageInfo samplerDesc = {};
        samplerDesc.sampler = sampler;
        _samplers[descIdx] = samplerDesc;
        _updatedSampler[descIdx] = true;
        _needUpdate = true;
    }

    void ITextureDescriptorSet::setTexture(int descIdx, vk::ImageView imageView, vk::ImageLayout layout)
    {
        vk::DescriptorImageInfo descriptorImageInfo = {};
        descriptorImageInfo.sampler = nullptr;
        descriptorImageInfo.imageLayout = layout;
        descriptorImageInfo.imageView = imageView;
        _textures[descIdx] = descriptorImageInfo;
        _updatedTextures[descIdx] = true;
        _needUpdate = true;
    }

    void ITextureDescriptorSet::setTexture(int descIdx,
                                           vk::ImageView imageView,
                                           vk::Sampler sampler,
                                           vk::ImageLayout layout)
    {
        vk::DescriptorImageInfo descriptorImageInfo = {};
        descriptorImageInfo.sampler = sampler;
        descriptorImageInfo.imageLayout = layout;
        descriptorImageInfo.imageView = imageView;

        vk::DescriptorImageInfo samplerDesc = {};
        samplerDesc.sampler = sampler;
        _samplers[descIdx] = samplerDesc;
        _updatedSampler[descIdx] = true;

        _textures[descIdx] = descriptorImageInfo;
        _updatedTextures[descIdx] = true;
        _needUpdate = true;
    }
}
