//
// Created by Enrique on 18/07/2021.
//

#include <Factory/VKFactory.h>
#include "VKResources.h"

namespace scraphat::render::vulkan
{
	VKResources::VKResources(shared_ptr<VKCore> vulkanCore)
	{
		//the object creator
		_factory = make_shared<VKFactory>(vulkanCore, true);

		//to store the shaders and don't compile it more than once
		_shaderManager = make_shared<VKShaderManager>(vulkanCore);

		//to store the texturesIdx and don't compile it more than once
		_textureManager = make_shared<VKTextureManager>(vulkanCore);

		//to store the samplers and don't compile it more than once
		_samplerManager = make_shared<VKSamplerManager>(vulkanCore);
	}

	shared_ptr<VKTextureManager> VKResources::getTextureManager()
	{
		return _textureManager;
	}

	shared_ptr<VKSamplerManager> VKResources::getSamplerManager()
	{
		return _samplerManager;
	}

	shared_ptr<IResourceFactory> VKResources::getFactory()
	{
		return _factory;
	}

	shared_ptr<VKShaderManager> VKResources::getShaderManager()
	{
		return _shaderManager;
	}
}