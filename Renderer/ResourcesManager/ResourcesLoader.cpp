//
// Created by Enrique on 25/01/2022.
//

#include "ResourcesLoader.h"
namespace scraphat::render::vulkan
{
    ResourcesLoader::ResourcesLoader(shared_ptr<IResourceFactory> factory)
    {
        _factory = factory;
    }

    void ResourcesLoader::setVKResources(shared_ptr<VKResources> resource)
    {
        _resource = resource;
    }

    void ResourcesLoader::setTexturesPath(shared_ptr<vector<TextureDescription>> textures)
    {
        _texturesPath = textures;
    }

    void ResourcesLoader::setIBLCubeMapPath(shared_ptr<vector<string>> iblCubeMap, TextureDescription::TEXTURE_DESC_FORMAT format)
    {
        _iblCubeBoxTextures = iblCubeMap;
        _iblCubeBoxFormat = format;
    }

    void ResourcesLoader::setIBLIrradiancePath(shared_ptr<vector<string>> iblIrradiance, TextureDescription::TEXTURE_DESC_FORMAT format)
    {
        _iblIrradianceCubeTextures = iblIrradiance;
        _iblIrradianceFormat = format;
    }

    void ResourcesLoader::setIBLMonteCarloPath(shared_ptr<unordered_map<int,shared_ptr<vector<string>>>> iblMonteCarlo, TextureDescription::TEXTURE_DESC_FORMAT format)
    {
        _iblMonteCarloCubeTextures = iblMonteCarlo;
        _iblMonteCarloFormat = format;
    }

    void ResourcesLoader::setIBLBDRFPath(string bdrfTexture, TextureDescription::TEXTURE_DESC_FORMAT format)
    {
        _iblBDRFTexture = bdrfTexture;
        _iblBDRFFormat = format;
    }

    void ResourcesLoader::setShadersPath(shared_ptr<vector<ShaderDesc>> shaderPath)
    {
        _shadersPath = shaderPath;
    }

    void ResourcesLoader::setSamplers(shared_ptr<vector<vk::SamplerCreateInfo>> samplers)
    {
        _samplers = samplers;
    }

    void ResourcesLoader::buildTextures()
    {
        auto textMan = _resource->getTextureManager();
        auto size = _texturesPath->size();
        for (int i = 0; i < size; ++i)
        {
            //it is a file path
            if (_texturesPath->at(i).type == TextureDescription::TEXTURE_DESC_CONFIG::TYPE_FILE_PATH)
            {
                string absolute = PathHelper::getAbsolute(_texturesPath->at(i).path);
                textMan->buildTextureFromFile(absolute, _texturesPath->at(i).format == TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_SRGB ? vk::Format::eR8G8B8A8Srgb : vk::Format::eR8G8B8A8Unorm);
            }
            else
            {
                //it is a color type
                textMan->buildTextureFromColor(_texturesPath->at(i).color, _texturesPath->at(i).color);
            }
        }
    }

    void ResourcesLoader::buildShaders()
    {
        auto size = _shadersPath->size();
        vk::ShaderModule ps, vs;
        for (int i = 0; i < size; ++i)
        {
            string absolute = PathHelper::getAbsolute(_shadersPath->at(i).path);
            switch (_shadersPath->at(i).type)
            {
                case SHADER_TYPE::PIXEL_SHADER:
                    if (_shadersPath->at(i).extension == SHADER_EXT::SHADER_SPV)
                        ps = _resource->getShaderManager()->buildShaderModule(absolute, SHADER_TYPE::PIXEL_SHADER);
                    break;

                case SHADER_TYPE::VERTEX_SHADER:

                    if (_shadersPath->at(i).extension == SHADER_EXT::SHADER_SPV)
                        vs = _resource->getShaderManager()->buildShaderModule(absolute, SHADER_TYPE::VERTEX_SHADER);
                    break;
            }
        }
    }

    void ResourcesLoader::buildSamplers()
    {
        auto size = _samplers->size();
        auto samplerMan = _resource->getSamplerManager();
        for (int i = 0; i < size; ++i)
        {
            if (!samplerMan->exist(_samplers->at(i)))
                samplerMan->buildSampler(_samplers->at(i));
        }
    }

    void ResourcesLoader::buildIBLTextures()
    {
        auto textMan = _resource->getTextureManager();
        if (_iblCubeBoxTextures != nullptr)
            textMan->buildCubeMapFromFiles(_iblCubeBoxTextures, _iblCubeBoxFormat == TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_SRGB ? vk::Format::eR8G8B8A8Srgb : vk::Format::eR8G8B8A8Unorm);

        if (_iblIrradianceCubeTextures != nullptr)
            textMan->buildCubeMapFromFiles(_iblIrradianceCubeTextures, _iblIrradianceFormat == TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_SRGB ? vk::Format::eR8G8B8A8Srgb : vk::Format::eR8G8B8A8Unorm);

        if (_iblMonteCarloCubeTextures != nullptr)
            textMan->buildCubeBoxWithMipsFromFile(_iblMonteCarloCubeTextures, _iblIrradianceFormat == TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_SRGB ? vk::Format::eR8G8B8A8Srgb : vk::Format::eR8G8B8A8Unorm);

        if (!_iblBDRFTexture.empty())
            textMan->buildTextureFromFile(_iblBDRFTexture, _iblBDRFFormat == TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_SRGB ? vk::Format::eR8G8B8A8Srgb : vk::Format::eR8G8B8A8Unorm);
    }

    void ResourcesLoader::buildAll()
    {
        if (_texturesPath != nullptr)
            buildTextures();

        if (_samplers != nullptr)
            buildSamplers();

        if (_shadersPath != nullptr)
            buildShaders();

        buildIBLTextures();
    }

}