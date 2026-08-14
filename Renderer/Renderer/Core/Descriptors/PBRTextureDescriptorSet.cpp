//
// Created by Enrique on 26/11/2021.
//

#include <Def/BufferSlots.h>
#include "PBRTextureDescriptorSet.h"

namespace scraphat::render::vulkan
{
    PBRTextureDescriptorSet::PBRTextureDescriptorSet(shared_ptr<Globals> globals,
                                                     vk::DescriptorSet descSet,
                                                     vk::DescriptorSetLayout descSetLayout):
            ITextureDescriptorSet(globals, descSet, descSetLayout)
    {
        _samplers.resize(PBR_SET_SAMPLER_SIZE);
        _updatedSampler.resize(PBR_SET_SAMPLER_SIZE);

        _textures.resize(PBR_SET_ARRAY_SIZE);
        _updatedTextures.resize(PBR_SET_ARRAY_SIZE);

        for (int i=0; i < PBR_SET_SAMPLER_SIZE; ++i) _updatedSampler[i] = false;
        for (int i=0; i < PBR_SET_ARRAY_SIZE; ++i) _updatedTextures[i] = false;
    }

    void PBRTextureDescriptorSet::update()
    {
        _needUpdate = false;
        //creating the descImage for each texture in the array
        auto textMan = _globals->getResources()->getTextureManager();
        auto samplerMan = _globals->getResources()->getSamplerManager();
        auto defaultColor = glm::vec4(0, 0, 0, 0);

        vk::ImageView defaultTexture;
        if (textMan->exist(defaultColor))
            defaultTexture = textMan->getImageView(defaultColor);
        else
            defaultTexture = textMan->buildTextureFromColor(defaultColor, defaultColor);

        auto albedoSampCI = _factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eRepeat);

        vk::Sampler defaultSampler;
        if (samplerMan->exist(albedoSampCI))
            defaultSampler = samplerMan->get(albedoSampCI);
        else
            defaultSampler = samplerMan->buildSampler(albedoSampCI);

        for (uint32_t i = 0; i < PBR_SET_SAMPLER_SIZE; ++i)
            if (!_updatedSampler[i])
                _samplers[i] = defaultSampler;

        for (uint32_t i = 0; i < PBR_SET_ARRAY_SIZE; ++i)
            if (!_updatedTextures[i])
            {
                _textures[i].sampler = nullptr;
                _textures[i].imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
                _textures[i].imageView = defaultTexture;
            }

        vector<vk::WriteDescriptorSet> writeDescSets(PBR_SET_BIND_COUNT);

        writeDescSets[PBR_SET_SM_SAMPLER_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                      _descriptorSet,
                                                                                      &_samplers[0],
                                                                                      PBR_SET_SM_SAMPLER_SLOT);

        writeDescSets[PBR_SET_AO_SAMPLER_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                      _descriptorSet,
                                                                                      &_samplers[1],
                                                                                      PBR_SET_AO_SAMPLER_SLOT);

        writeDescSets[PBR_SET_TEXTURES_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampledImage,
                                                                                    _descriptorSet,
                                                                                    _textures.data(),
                                                                                    PBR_SET_TEXTURES_SLOT,
                                                                                    _textures.size());
        _globals->getCore()->vkDevice.updateDescriptorSets(writeDescSets.size(), writeDescSets.data(), 0, nullptr);

    }

}