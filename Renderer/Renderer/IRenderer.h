//
// Created by Enrique on 27/07/2021.
//

#ifndef VULKAN_RENDERER_IRENDERER_H
#define VULKAN_RENDERER_IRENDERER_H
#include <memory>
#include <glm/glm.hpp>
#include <vulkan/vulkan.hpp>
#include <Model/IModel.h>
#include <Renderer/Core/VKRender.h>
#include "Light.h"
#include "Camera.h"
#include <Image/RecordedImageExport.h>
#include <Def/SCREEN_RENDER_TYPE.h>
#include <Def/RENDERER_TYPE.h>

/**
 * Interface Class for Renderer..
 *
 * */

using namespace std;
namespace scraphat::render::vulkan
{
	class IRenderer
	{
	public:
		// Pointers
		typedef std::unique_ptr <IRenderer> UPtr;
		typedef std::shared_ptr <IRenderer> SPtr;

		typedef unordered_map<size_t, IModel::SPtr>::iterator ItModel;
		typedef unordered_map<size_t, Light::SPtr>::iterator ItLight;

		IRenderer(shared_ptr<Globals> globals);

		void setGlobals(shared_ptr <Globals> globals);

		//model stuff
		void addModel(const IModel::SPtr& model);

		void setModels(IModel::SVectorPtr models);

		IModel::SVectorPtr getModels();

		void setTextureLibrary(shared_ptr<vector<vk::ImageView>> textures);

		/*void removeModel(IModel::SPtr model);

		void removeModel(size_t id);*/

		size_t getModelCount();

		//camera stuff
		void setCameraPosition(glm::vec3 camera);

		void setCamera(shared_ptr<Camera> camera);

		//light stuff
		void addLight(const Light::SPtr& light);

		void setLights(Light::SVectorPtr lights);

		Light::SVectorPtr getLights();

		/*void removeLight(Light::SPtr light);

		void removeLight(size_t id);*/

		size_t getLightCount();

		void setBackgroundColor(float r, float g, float b, float a = 1.0f);

		void setAmbientLight(float r, float g, float b, float a = 1.0f);

		//up to 100
		void setJPGQuality(int quality);

		glm::vec4 getAmbientLight();

		void setDefaultWorldMatrix(glm::mat4x4 matrix);

		void setRenderParams(float attenuationA, float attenuationB, float exposure, float ambientIntensity,
		                     float exposureV2);

		virtual void restartModels() = 0;

		virtual void beginFrame() = 0;

		virtual void endFrame() = 0;

		uint32_t getWidth() const;

		uint32_t getHeight() const;

		void setRenderVP(int idx);

		void setHeight(int height);

		void setWidth(int width);

		void setRecordImages(bool recordImages);

        void recordImages(int amountImages);

        void flush();

        void setScreenRenderType(SCREEN_RENDER_TYPE screenRender);

        shared_ptr<vector<shared_ptr<RecordedImageExport>>> getRenderedImages();

        virtual void setIBLRendering(bool iblEnable) = 0;
        virtual void setSkyBoxRendering(bool skyBoxEnable) = 0;
        virtual void setShadowCatcherRendering(bool shadowCatcherEnable) = 0;
        virtual void setBackgroundRendering(shared_ptr<vector<string>> backgroundImages) = 0;
        virtual void restart() = 0;

		//virtual void saveLastRenderToFile(string path, string filename) = 0;

		// return the last render _image in memory
		//virtual shared_ptr <MemoryStreamExport> getLastRenderImage() = 0;

		// return the last render _image in memory
		//virtual MemoryStreamExport::ArrayOfMemoryStreamImages
		//getLastRenderImageUsingVP(vector <D3D11_VIEWPORT> viewports) = 0;

		//virtual ComPtr <ID3D11Device> getDevice() = 0;

        virtual void setRendererType(RENDERER_TYPE rendererType) = 0;

		virtual void render() = 0;

		virtual void init() = 0;

		virtual void initPipeline() = 0;


	protected:
        virtual void setupPassesParams() = 0;

        int _amountImagesToRecord = 0;
        shared_ptr<vector<shared_ptr<RecordedImageExport>>> _imagesToExport = nullptr;
        bool _recordImages = false;
        SCREEN_RENDER_TYPE _screenRenderType;

		const glm::vec4 SHADOWMAP_BACKGROUND = {1.0f, 1.0f, 1.0f, 1.0f};
		//const XMFLOAT4 ADDITIVE_BACKGROUND = { 0.0f,0.0f,0.0f,0.0f };

		//to store the models as an array..
		IModel::SVectorPtr _models;

		//lights
		//unordered_map <size_t, Light::SPtr> _lights;
		Light::SVectorPtr _lights;

		RenderParamsBufferType _renderParams = {};

		glm::vec4 _backgroundColor = {1, 1, 1, 1}, _ambientLight = {};

		int _jpgQuality = 85;

		shared_ptr <Camera> _camera = nullptr;

		glm::mat4x4 _worldMatrixDefault = {};

		int _width = 0, _height = 0;
		bool _dirtyDimensions = false;

		shared_ptr <Globals> _globals;
        shared_ptr<IResourceFactory> _factory;

        shared_ptr<vector<vk::ImageView>> _texturesLib;
    };
}

#endif //VULKAN_RENDERER_IRENDERER_H
