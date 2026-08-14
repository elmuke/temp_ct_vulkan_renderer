//
// Created by Enrique on 27/11/2021.
//

#include "TemporalTextureDescriptorSet.h"
namespace scraphat::render::vulkan
{
    TemporalTextureDescriptorSet::TemporalTextureDescriptorSet(shared_ptr<Globals> globals,
                                                             vk::DescriptorSet descSet,
                                                             vk::DescriptorSetLayout descSetLayout):
            ITextureDescriptorSet(globals, descSet, descSetLayout)
    {
        _samplers.resize(TEMPORAL_SET_SAMPLER_SIZE);
        _updatedSampler.resize(TEMPORAL_SET_SAMPLER_SIZE);

        _textures.resize(TEMPORAL_SET_TEXTURE_ARRAY_SIZE);
        _updatedTextures.resize(TEMPORAL_SET_TEXTURE_ARRAY_SIZE);

        for (int i=0; i < TEMPORAL_SET_SAMPLER_SIZE; ++i) _updatedSampler[i] = false;
        for (int i=0; i < TEMPORAL_SET_TEXTURE_ARRAY_SIZE; ++i) _updatedTextures[i] = false;
    }

    void TemporalTextureDescriptorSet::update()
    {
        _needUpdate = false;
        //creating the descImage for each texture in the array
        auto albedoSampCI = _factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eRepeat);
        auto textMan = _globals->getResources()->getTextureManager();
        auto samplerMan = _globals->getResources()->getSamplerManager();
        auto defaultColor = glm::vec4(0, 0, 0, 0);

        vk::ImageView defaultTexture;
        if (textMan->exist(defaultColor))
            defaultTexture = textMan->getImageView(defaultColor);
        else
            defaultTexture = textMan->buildTextureFromColor(defaultColor, defaultColor);

        vk::Sampler defaultSampler;
        if (samplerMan->exist(albedoSampCI))
            defaultSampler = samplerMan->get(albedoSampCI);
        else
            defaultSampler = samplerMan->buildSampler(albedoSampCI);

        for (uint32_t i = 0; i < TEMPORAL_SET_SAMPLER_SIZE; ++i)
            if (!_updatedSampler[i])
                _samplers[i].sampler = defaultSampler;

        for (uint32_t i = 0; i < TEMPORAL_SET_TEXTURE_ARRAY_SIZE; ++i)
            if (!_updatedTextures[i])
            {
                _textures[i].sampler = nullptr;
                _textures[i].imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
                _textures[i].imageView = defaultTexture;
            }

        vector<vk::WriteDescriptorSet> writeDescSets(TEMPORAL_SET_SIZE);

        writeDescSets[TEMPORAL_SET_SAMPLER0_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                      _descriptorSet,
                                                                                      &_samplers[0],
                                                                                         TEMPORAL_SET_SAMPLER0_SLOT);

        writeDescSets[TEMPORAL_SET_SAMPLER1_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                      _descriptorSet,
                                                                                      &_samplers[1],
                                                                                         TEMPORAL_SET_SAMPLER1_SLOT);

        writeDescSets[TEMPORAL_SET_ARRAY_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampledImage,
                                                                                            _descriptorSet,
                                                                                            _textures.data(),
                                                                                            TEMPORAL_SET_ARRAY_SLOT,
                                                                                            _textures.size());

        _globals->getCore()->vkDevice.updateDescriptorSets(writeDescSets.size(), writeDescSets.data(), 0, nullptr);

    }
}