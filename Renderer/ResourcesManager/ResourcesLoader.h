//
// Created by Enrique on 25/01/2022.
//

#ifndef VULKAN_RENDERER_RESOURCESLOADER_H
#define VULKAN_RENDERER_RESOURCESLOADER_H

#pragma once
#include <memory>
#include <Mesh/mesh_enums.h>
#include <Utils/PathHelper.h>
#include <Export/TextureDescription.h>
#include <vulkan/vulkan.hpp>
#include "VKResources.h"

using namespace std;

namespace scraphat::render::vulkan
{
    /*
    Class to load and fill any resource by using a VKResource instance and with predefined format
    */
    class ResourcesLoader
    {
    public:

        //The shader format (CSO-> built shader, HLSL-> to build shader)
        enum SHADER_EXT
        {
            SHADER_SPV, SHADER_TEXT
        };

        //shader description:
        // path -> the shader path
        // type -> the shader type (PIXEL_SHADER, VERTEX_SHADER, COMPUTE_SHADER)
        // extension -> the shader extension to use it to know how to build the shader
        struct ShaderDesc
        {
            string path;
            SHADER_TYPE type;
            SHADER_EXT extension;

            ShaderDesc(string shaderPath, SHADER_TYPE shaderType, SHADER_EXT shaderExtension)
            {
                path = shaderPath;
                type = shaderType;
                extension = shaderExtension;
            }
        };

    public:

        //the builder
        ResourcesLoader(shared_ptr<IResourceFactory> factory);
        //set resources to store after built
        void setVKResources(shared_ptr<VKResources> resources);

        void setTexturesPath(shared_ptr<vector<TextureDescription>> textures);

        void setIBLCubeMapPath(shared_ptr<vector<string>> iblCubeMap, TextureDescription::TEXTURE_DESC_FORMAT format);
        void setIBLIrradiancePath(shared_ptr<vector<string>> iblIrradiance, TextureDescription::TEXTURE_DESC_FORMAT format);
        void setIBLMonteCarloPath(shared_ptr<unordered_map<int,shared_ptr<vector<string>>>> iblMonteCarlo, TextureDescription::TEXTURE_DESC_FORMAT format);
        void setIBLBDRFPath(string bdrfTexture, TextureDescription::TEXTURE_DESC_FORMAT format);

        void setShadersPath(shared_ptr<vector<ShaderDesc>> shaderPath);
        void setSamplers(shared_ptr<vector<vk::SamplerCreateInfo>> samplers);
        //build all resources and stores it into resource instance
        void buildAll();

    private:
        //list of textures description
        shared_ptr<vector<TextureDescription>> _texturesPath = nullptr;

        //list of ibl irradiance textures path
        shared_ptr<vector<string>> _iblIrradianceCubeTextures = nullptr;
        TextureDescription::TEXTURE_DESC_FORMAT _iblIrradianceFormat;

        //list of ibl sky box textures path
        shared_ptr<vector<string>> _iblCubeBoxTextures = nullptr;
        TextureDescription::TEXTURE_DESC_FORMAT _iblCubeBoxFormat;

        //list of ibl monte carlo textures path
        shared_ptr<unordered_map<int,shared_ptr<vector<string>>>>  _iblMonteCarloCubeTextures = nullptr;
        TextureDescription::TEXTURE_DESC_FORMAT _iblMonteCarloFormat;

        //bdrf texture
        string _iblBDRFTexture;
        TextureDescription::TEXTURE_DESC_FORMAT _iblBDRFFormat;

        //list of shaders description
        shared_ptr<vector<ShaderDesc>> _shadersPath = nullptr;

        //list of samplers to build it
        shared_ptr<vector<vk::SamplerCreateInfo>> _samplers = nullptr;

        //the resource to store the built resources
        shared_ptr<VKResources> _resource = nullptr;

        shared_ptr<IResourceFactory> _factory = nullptr;

        void buildTextures();
        void buildShaders();
        void buildSamplers();
        void buildIBLTextures();
    };

}

#endif //VULKAN_RENDERER_RESOURCESLOADER_H
