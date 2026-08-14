//
// Created by Enrique on 26/07/2021.
//

#include "VKShaderManager.h"
namespace scraphat::render::vulkan
{
	VKShaderManager::VKShaderManager(shared_ptr<VKCore> core)
	{
        _deletorQueue = make_shared<DeletorQueue>();
        _factory = make_shared<VKFactory>(core, _deletorQueue, true);
    }

    vk::ShaderModule VKShaderManager::buildShaderModule(string shaderPath, SHADER_TYPE shaderType)
    {
        vk::ShaderModule shaderModule;
        if (!exist(shaderType, shaderPath))
        {
            shaderModule = _factory->buildShaderModule(shaderPath);
            _shaderMap[shaderType][shaderPath] = shaderModule;
        }
        else
            shaderModule = _shaderMap[shaderType][shaderPath];

        return shaderModule;
    }

	vk::ShaderModule VKShaderManager::get(SHADER_TYPE shaderType, string path)
	{
		//does not exists
		if (!exist(shaderType, path))
		{
			//TODO: future, build it..
			return nullptr;
		}

		return _shaderMap[shaderType][path];
	}

	bool VKShaderManager::exist(SHADER_TYPE shaderType, string path)
	{
		return _shaderMap[shaderType].find(path) != _shaderMap[shaderType].end();
	}

    int VKShaderManager::count(SHADER_TYPE shaderType)
    {
        return _shaderMap[shaderType].size();
    }

    VKShaderManager::~VKShaderManager()
    {
        _deletorQueue->flush();
    }
}