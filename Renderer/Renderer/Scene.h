//
// Created by Enrique on 28/07/2021.
//

#ifndef VULKAN_RENDERER_SCENE_H
#define VULKAN_RENDERER_SCENE_H

#include <Renderer/IRenderer.h>
#include <Renderer/Camera.h>
#include <memory>
#include <Renderer/Light.h>
#include <chrono>
#include <ctime>
#include <Memory/MemoryStreamExport.h>


/**
 * A scene contains all objects in the world, lights, cameras and models
 */
using namespace std;

namespace scraphat::render::vulkan
{

/**
 * Class containing all the objects in the scene
 */
	class Scene
	{

	public:

		Scene();

		void reserveMemoryForModels(int modelNumber);
		void reserveMemoryForLights(int lightNumber);

		void setLights(Light::SVectorPtr lights);
		void setModels(IModel::SVectorPtr models);

		//Scene(IRenderer::SPtr renderer, Light::SVectorPtr lights);

		// Unique Pointer to the Scene
		typedef std::unique_ptr<Scene> UPtr;

		// Shared Pointer to the Scene
		typedef std::shared_ptr<Scene> SPtr;

		// Gets the bounding box of the entire Scene
		BoundingBox getBoundingBox();

		void addLight(Light::SPtr light);

		// Add a model
		void addModel(IModel::SPtr model);

		uint32_t getModelCount();

		// Sets the active camera in the scene
		void setCamera(shared_ptr<Camera> camera);

		// Renders the scene
		void render();

		long long unsigned int getTicks();

		// Renders the scene
		//void renderUsingViewPorts(int amountVP, vector<D3D11_VIEWPORT> viewports);

		// Clear the entire scene
		void clear();

		// Clear the models of the scene
		void clearModels();

		void init();

		// Sets the renderer
		void setRenderer(IRenderer::SPtr renderer);

		IModel::SPtr getModel(int idx);

		// Makes it so the camera sees the entire scene
		void adjustCameraToBoundingBox();

        shared_ptr<vector<shared_ptr<RecordedImageExport>>> getRenderedImages(int degrees);
		/*MemoryStreamExport::ArrayOfMemoryStreamImages getRenderedImagesUsingVP(int degrees, vector<D3D11_VIEWPORT> viewports);*/

    private:
        // Camera in the scene
        shared_ptr<Camera> _camera = nullptr;

        // Renderer to render the scene
        IRenderer::SPtr _renderer = nullptr;

        // Lights in the scene
        Light::SVectorPtr _lights = nullptr;

        // Models in the scene
        IModel::SVectorPtr _models = nullptr;

        bool _initTicks = false;
        std::chrono::time_point<std::chrono::steady_clock> _start, _end;


	};

}

#endif //VULKAN_RENDERER_SCENE_H
