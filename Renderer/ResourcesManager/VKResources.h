//
// Created by Enrique on 18/07/2021.
//

#ifndef VULKAN_RENDERER_VKRESOURCES_H
#define VULKAN_RENDERER_VKRESOURCES_H

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <ResourcesManager/VKSamplerManager.h>
#include <ResourcesManager/VKTextureManager.h>
#include <ResourcesManager/VKShaderManager.h>
#include <Factory/IResourceFactory.h>

using namespace std;

namespace scraphat::render::vulkan
{
	/*
	Class to store all associated resources to the render like:
	- ShaderManager
	- TextureManager
	- RasterizerManager
	- SamplerManager
	- IResourceFactory
	*/
	class VKResources
	{
	public:
		VKResources(shared_ptr<VKCore> vulkanCore);

		shared_ptr<VKTextureManager> getTextureManager();
		shared_ptr<VKSamplerManager> getSamplerManager();
		shared_ptr<IResourceFactory> getFactory();
		shared_ptr<VKShaderManager> getShaderManager();

	private:
		//to store the shaders and don't compile it more than once
		shared_ptr<VKShaderManager> _shaderManager = nullptr;

		//to store the texturesIdx and don't compile it more than once
		shared_ptr<VKTextureManager> _textureManager = nullptr;

		//to store the samplers and don't compile it more than once
		shared_ptr<VKSamplerManager> _samplerManager = nullptr;

		//the object creator
		shared_ptr<IResourceFactory> _factory = nullptr;

	};
}

#endif //VULKAN_RENDERER_VKRESOURCES_H
