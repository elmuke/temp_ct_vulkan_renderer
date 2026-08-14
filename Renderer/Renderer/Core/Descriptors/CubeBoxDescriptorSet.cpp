//
// Created by Enrique on 11/04/2022.
//

#include "CubeBoxDescriptorSet.h"
namespace scraphat::render::vulkan
{
    CubeBoxDescriptorSet::CubeBoxDescriptorSet(shared_ptr<Globals> globals,
                                                             vk::DescriptorSet descSet,
                                                             vk::DescriptorSetLayout descSetLayout) :
            ITextureDescriptorSet(globals, descSet, descSetLayout)
    {

        //same amount of textures as samplers
        _samplers.resize(CUBEBOX_SET_TEXTURE_SIZE);
        _updatedSampler.resize(CUBEBOX_SET_TEXTURE_SIZE);

        _textures.resize(CUBEBOX_SET_TEXTURE_SIZE);
        _updatedTextures.resize(CUBEBOX_SET_TEXTURE_SIZE);

        for (int i = 0; i < CUBEBOX_SET_TEXTURE_SIZE; ++i) _updatedSampler[i] = false;
        for (int i = 0; i < CUBEBOX_SET_TEXTURE_SIZE; ++i) _updatedTextures[i] = false;
    }

    void CubeBoxDescriptorSet::update()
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

        auto cubemapSampCI = _factory->createSamplerCI(
                vk::Filter::eLinear,
                vk::SamplerAddressMode::eClampToEdge,
                vk::BorderColor::eFloatOpaqueWhite,
                0.0f,
                0.0f,
                0.0f,
                //sampler.maxLod = cubeMap.mipLevels;
                VK_LOD_CLAMP_NONE,
                vk::CompareOp::eNever);

        vk::Sampler defaultSampler;
        if (samplerMan->exist(cubemapSampCI))
            defaultSampler = samplerMan->get(cubemapSampCI);
        else
            defaultSampler = samplerMan->buildSampler(cubemapSampCI);

        for (uint32_t i = 0; i < CUBEBOX_SET_TEXTURE_SIZE; ++i)
            if (!_updatedTextures[i])
            {
                _textures[i].sampler = defaultSampler;
                _textures[i].imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
                _textures[i].imageView = defaultTexture;
            }
            else
                if (!_textures[i].sampler)
                    if (_updatedSampler[i])
                        _textures[i].sampler = _samplers[i].sampler;
                    else
                        _textures[i].sampler = defaultSampler;


        vector<vk::WriteDescriptorSet> writeDescSets(CUBEBOX_SET_TEXTURE_SIZE);

        for (int i=0; i<CUBEBOX_SET_TEXTURE_SIZE; ++i)
        {
            writeDescSets[i] = _factory->createWriteDescriptorImage(vk::DescriptorType::eCombinedImageSampler,
                                                                    _descriptorSet,
                                                                    &_textures[i],
                                                                    i);
        }
        /*
        writeDescSets[CUBEBOX_SET_TEXTURE_SAMPLER_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eCombinedImageSampler,
                                                                                  _descriptorSet,
                                                                                  &_textures[CUBEBOX_SET_TEXTURE_SAMPLER_SLOT],
                                                                                  CUBEBOX_SET_TEXTURE_SAMPLER_SLOT);

        writeDescSets[CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eCombinedImageSampler,
                                                                                               _descriptorSet,
                                                                                               &_textures[CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT],
                                                                                               CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT);

        writeDescSets[CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT] = _factory->createWriteDescriptorImage(vk::DescriptorType::eCombinedImageSampler,
                                                                                                          _descriptorSet,
                                                                                                          &_textures[CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT],
                                                                                                          CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT);
*/

        _globals->getCore()->vkDevice.updateDescriptorSets(writeDescSets.size(), writeDescSets.data(), 0, nullptr);

    }
}