//
// Created by Enrique on 30/11/2021.
//

#include "TextureLibraryDescriptorSet.h"
namespace scraphat::render::vulkan
{
    TextureLibraryDescriptorSet::TextureLibraryDescriptorSet(shared_ptr<Globals> globals,
                                                             vk::DescriptorSet descSet,
                                                             vk::DescriptorSetLayout descSetLayout) :
            ITextureDescriptorSet(globals, descSet, descSetLayout)
    {
        _samplers.resize(TEMPORAL_SET_SAMPLER_SIZE);
        _updatedSampler.resize(TEMPORAL_SET_SAMPLER_SIZE);

        _textures.resize(TEXTURE_LIBRARY_SIZE);
        _updatedTextures.resize(TEXTURE_LIBRARY_SIZE);

        for (int i = 0; i < TEMPORAL_SET_SAMPLER_SIZE; ++i) _updatedSampler[i] = false;
        for (int i = 0; i < TEXTURE_LIBRARY_SIZE; ++i) _updatedTextures[i] = false;
    }

    void TextureLibraryDescriptorSet::update()
    {
        /********************************START WRITE DESC FOR TEXTURE LIBRARY**************************/
        /*auto albedoSampCI = _factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eRepeat);
        auto nMapSampCI = _factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eClampToBorder);

        auto textMan = _globals->getResources()->getTextureManager();
        auto samplerMan = _globals->getResources()->getSamplerManager();
        auto defaultColor = glm::vec4(0, 0, 0, 0);

        vk::ImageView defaultTexture;
        if (textMan->exist(defaultColor))
            defaultTexture = textMan->get(defaultColor);
        else
            defaultTexture = textMan->buildTextureFromColor(defaultColor, defaultColor);


        //creating the write descriptors for texturesIdx..
        vk::DescriptorImageInfo albedoSampler = {};
        vk::DescriptorImageInfo nmapSampler = {};

        vk::Sampler albedoSamp, nmapSamp;
        if (samplerMan->exist(albedoSampCI))
            albedoSampler.sampler = samplerMan->get(albedoSampCI);
        else
            albedoSampler.sampler = samplerMan->buildSampler(albedoSampCI);

        if (samplerMan->exist(nMapSampCI))
            nmapSampler.sampler = samplerMan->get(nMapSampCI);
        else
            nmapSampler.sampler = samplerMan->buildSampler(nMapSampCI);

        for (uint32_t i = 0; i < TEXTURE_LIBRARY_SIZE; ++i)
            if (!_updatedTextures[i])
            {
                _textures[i].sampler = nullptr;
                _textures[i].imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
                _textures[i].imageView = defaultTexture;
            }

        //TEXTURE LIBRARY WILL BE ONLY ONE IN THE SYSTEM
        vector<vk::WriteDescriptorSet> writeDescSets(TEXTURE_LIBRARY_SET_SIZE);

        //the descriptor set of texturesIdx (Albedo, NMAP...) is the same for the double buffering..
        //Those texturesIdx and samplers will be IMMUTABLE
        writeDescSets[TEXTURE_LIBRARY_SET_ALBEDO_SAMPLER_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                        _descriptorSet,
                                                                                        &albedoSampler,
                                                                                        TEXTURE_LIBRARY_SET_ALBEDO_SAMPLER_SLOT);

        writeDescSets[TEXTURE_LIBRARY_SET_NMAP_SAMPLER_SLOT]  = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                      _descriptorSet,
                                                                                      &nmapSampler,
                                                                                      TEXTURE_LIBRARY_SET_NMAP_SAMPLER_SLOT);

        writeDescSets[TEXTURE_LIBRARY_ARRAY_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampledImage,
                                                                                         _descriptorSet,
                                                                                         _textures.data(),
                                                                                         TEXTURE_LIBRARY_ARRAY_SLOT,
                                                                                     (int)TEXTURE_LIBRARY_SIZE);

        _globals->getCore()->vkDevice.updateDescriptorSets(writeDescSets.size(), writeDescSets.data(),0,nullptr);
*/
        //WILL DO NOTHING!!!
        //THIS SET WILL BE NO UPDATABLE
    }
}