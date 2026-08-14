//
// Created by Enrique on 29/07/2021.
//

#ifndef VULKAN_RENDERER_RENDERBUILDER_H
#define VULKAN_RENDERER_RENDERBUILDER_H
#include <string>
#include <vector>
#include <memory>
#include "IRender.h"
#include <Export/VKRenderBuilder.h>
#include <ResourcesManager/ResourcesLoader.h>
#include <ResourcesManager/TextureConfigLoader.h>
#include <Renderer/Renderer.h>
#include <Def/IBLPath.h>
#include <Utils/PathHelper.h>
#include <Interface/RenderInterface.h>
#include <Settings/SystemSettings.h>
#define WINDOWS

using namespace std;
namespace scraphat::render::vulkan
{
	class RenderBuilder
	{
    public:
        RenderBuilder();

        void setRotationDegree(int degrees);

        // working directory (where the ini file and the shaders are)
        void setWorkingPath(std::string workingPath);

        void setIniFile(std::string fileName);

        // List of texture CONFIG files to be loaded in render resources
        void setTextures(std::shared_ptr <std::vector<string>> texturePaths);

        void setLogger(std::shared_ptr <spdlog::logger> logger);

        //to override the ibl working path
        void overrideIBLWorkingPath(string iblPath);

        std::shared_ptr<IRender> buildRender();

	private:
        shared_ptr<IResourceFactory> _factory;
        shared_ptr<RenderInterface> _render;
        shared_ptr<Window> _window;
        shared_ptr<VKRenderBuilder> _builder;
        shared_ptr<Renderer> _renderer;
        shared_ptr<Globals> _globals;
        shared_ptr<Camera> _camera;

        string _iblOverridePath;
        bool _iblOverride = false;

		//rotation degree
		int _rotationDegree = 90;

		//working path
		string _workingPath = "";

		//ini file
		string _iniFile = "";

		//the logger
		shared_ptr <spdlog::logger> _logger = nullptr;

		//to store the textures file path
		std::shared_ptr <std::vector<string>> _texturesConfFilePath = nullptr;

        shared_ptr<SystemSettings> _settings;
        Light::SVectorPtr _lights;

		//resources of the render
        shared_ptr<VKResources> _resources;

        //vulkan core
        shared_ptr<VKCore> _core;

		void readIniFile();

        /**************************************Functions******************************/
        shared_ptr<vector<ResourcesLoader::ShaderDesc>> getShaders();
        shared_ptr<vector<vk::SamplerCreateInfo>> getSamplers();
        shared_ptr<vector<TextureDescription>> getTextures();
        void buildResources();

        void buildRenderer();

	};

}
#endif //VULKAN_RENDERER_RENDERBUILDER_H
