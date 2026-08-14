//
// Created by Enrique on 26/07/2021.
//

#ifndef VULKAN_RENDERER_VKSHADERMANAGER_H
#define VULKAN_RENDERER_VKSHADERMANAGER_H
#include <string>
#include <vulkan/vulkan.hpp>
#include <Def/SHADER_TYPE.h>
#include <Factory/VKFactory.h>

/**
 * VKShaderManager: Shader Manager for Vulkan passes
 * */

using namespace std;
namespace scraphat::render::vulkan
{
	class VKShaderManager
	{
	public:
		VKShaderManager(shared_ptr<VKCore> core);

        vk::ShaderModule  buildShaderModule(string shaderPath, SHADER_TYPE shaderType);

		vk::ShaderModule get(SHADER_TYPE shaderType, string path);

		bool exist(SHADER_TYPE shaderType, string path);

        int count(SHADER_TYPE shaderType);

		~VKShaderManager();

		private:
			// vertex Shader map <path, vertex shader pointer>
			unordered_map<string, vk::ShaderModule> _shaderMap[SHADER_TYPE::SHADER_SIZE];

			shared_ptr<IResourceFactory> _factory;
            shared_ptr<DeletorQueue> _deletorQueue;

		};
}


#endif //VULKAN_RENDERER_VKSHADERMANAGER_H
