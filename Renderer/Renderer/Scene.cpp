//
// Created by Enrique on 28/07/2021.
//

#include "Scene.h"
#include <Image/VKToJPGMemoryExport.h>

namespace scraphat::render::vulkan
{
	Scene::Scene()
	{
		_lights = make_shared<vector<Light::SPtr>>();
		_models = make_shared<vector<IModel::SPtr>>();
	};

	void Scene::setRenderer(IRenderer::SPtr renderer)
	{
		_renderer = renderer;
	}

	void Scene::reserveMemoryForModels(int modelNumber)
	{
		_models->reserve(modelNumber);
	}

	void Scene::reserveMemoryForLights(int lightNumber)
	{
		_lights->reserve(lightNumber);
	}


/*
Scene::Scene(IRenderer::SPtr renderer, Light::SVectorPtr lights):
_renderer(renderer),
_lights(lights)
{
_models = make_shared<vector<IModel::SPtr>>();
}*/

	/*void Scene::renderUsingViewPorts(int degrees, vector<D3D11_VIEWPORT> viewports)
	{
		//convert degree into radians..
		float radians = XM_PI * degrees / 180;
		int images = 360 / degrees;
		float deg = 0;

		_renderer->setViewPorts(viewports);
		_renderer->beginFrame();

		auto tempCamera = make_shared<Camera>();
		*tempCamera = *_camera;

		for (int j = 0; j < images; j++)
		{
			_renderer->setRenderVP(j);
			tempCamera->setViewportHeight((uint32_t)viewports[j].Height);
			tempCamera->setViewportWidth((uint32_t)viewports[j].Width);
			//
			// Animate the models
			//
			XMMATRIX world = XMMatrixRotationY(deg);
			XMMATRIX view = tempCamera->getView();
			XMMATRIX projection = tempCamera->getProjection();

			_renderer->setDefaultWorldMatrix(world);

			auto size = _models->size();
			for (int i = 0; i < size; i++)
			{
				_models->at(i)->updateViewMatrix(view);
				_models->at(i)->UpdateViewWorld(world);
				_models->at(i)->updateViewProjections(projection);
			}
			_renderer->setCamera(tempCamera);
			_renderer->render();
			deg += radians;
		}
		_renderer->endFrame();
	}*/

	void Scene::render()
	{

		// Update our time
		static float t = 0.0f;
		static uint32_t dwTimeStart = 0;

		uint32_t dwTimeCur = getTicks();
		if (dwTimeStart == 0)
			dwTimeStart = dwTimeCur;
		t = (dwTimeCur - dwTimeStart) / 1000.0f;

		_renderer->beginFrame();

		//
		// Animate the models
		//
		glm::mat4x4 world = glm::rotate(glm::identity<glm::mat4x4>(), t, glm::vec3(0,1,0));
        glm::mat4x4 view = _camera->getView();
		glm::mat4x4 projection = _camera->getProjection();

		_renderer->setDefaultWorldMatrix(world);

		auto size = _models->size();
		for (int i = 0; i < size; i++)
		{
            _models->at(i)->updateViewMatrix(view);
            _models->at(i)->updateViewProjections(projection);
            _models->at(i)->updateViewWorld(world);
		}

		_renderer->render();
		_renderer->endFrame();
	}

	long long unsigned int Scene::getTicks()
	{
	    _end = std::chrono::steady_clock::now();

        auto time = _end - _start;
        //_start = _end;
        return std::chrono::duration<double, std::milli>(time).count();
    }

    shared_ptr<vector<shared_ptr<RecordedImageExport>>> Scene::getRenderedImages(int degrees)
	{
        float radians = glm::radians<float>(degrees);
        int images = 360 / degrees;
        float deg = 0;

		//set the render to record the amount of images..
		_renderer->recordImages(images);
		for (int i = 0; i < images; i++)
		{
            _renderer->beginFrame();

            glm::mat4x4 world = glm::rotate(glm::identity<glm::mat4x4>(), deg, glm::vec3(0,1,0));
            _renderer->setDefaultWorldMatrix(world);

            auto size = _models->size();
            for (int j = 0; j < size; j++)
                _models->at(j)->updateViewWorld(world);

            _renderer->render();
            _renderer->endFrame();
            deg += radians;
		}
		_renderer->flush();

		//getting the rendered images, need to be converted to MemoryStreamExport
		return _renderer->getRenderedImages();
	}

/*
	MemoryStreamExport::ArrayOfMemoryStreamImages Scene::getRenderedImagesUsingVP(int degrees, vector<D3D11_VIEWPORT> viewports)
	{
		//convert degree into radians..
		float radians = XM_PI * degrees / 180;
		int images = 360 / degrees;
		float deg = 0;

		_renderer->setViewPorts(viewports);
		_renderer->beginFrame();

		auto tempCamera = make_shared<Camera>();
		*tempCamera = *_camera;

		for (int j = 0; j < images; j++)
		{
			_renderer->setRenderVP(j);
			tempCamera->setViewportHeight((uint32_t)viewports[j].Height);
			tempCamera->setViewportWidth((uint32_t)viewports[j].Width);
			//
			// Animate the models
			//
			XMMATRIX world = XMMatrixRotationY(deg);
			XMMATRIX view = tempCamera->getView();
			XMMATRIX projection = tempCamera->getProjection();

			_renderer->setDefaultWorldMatrix(world);

			auto size = _models->size();
			for (int i = 0; i < size; i++)
			{
				_models->at(i)->updateViewMatrix(view);
				_models->at(i)->UpdateViewWorld(world);
				_models->at(i)->updateViewProjections(projection);
			}
			_renderer->setCamera(tempCamera);
			_renderer->render();
			deg += radians;
		}
		_renderer->endFrame();
		return _renderer->getLastRenderImageUsingVP(viewports);
	}*/

	void Scene::clear()
	{
		// TODO: Make sure all this actually releases memory
		_lights->clear();
		clearModels();
	}

	void Scene::clearModels()
	{
		_models->clear();
	}

	void Scene::setModels(IModel::SVectorPtr models)
	{
		_models = models;
	}

	void Scene::setLights(Light::SVectorPtr lights)
	{
		_lights = lights;
	}

	void Scene::init()
	{
//		_renderer->setLights(_lights);
//		_renderer->setModels(_models);
        _start = std::chrono::steady_clock::now();

	}

	void Scene::adjustCameraToBoundingBox() {
		if (_camera != nullptr)
			_camera->adjustToBoundingBox(getBoundingBox());
	}

	BoundingBox Scene::getBoundingBox()
	{
		/*BoundingBox result;
		result.minX = FLT_MAX;
		result.minY = FLT_MAX;
		result.minZ = FLT_MAX;
		result.maxX = FLT_MIN;
		result.maxY = FLT_MIN;
		result.maxZ = FLT_MIN;
		for (auto& m : _models.get()) {
			BoundingBox b = m->getBoundingBox();
			if (b.minX < result.minX) { result.minX = b.minX; }
			if (b.maxX > result.maxX) { result.maxX = b.maxX; }
			if (b.minY < result.minY) { result.minY = b.minY; }
			if (b.maxY > result.maxY) { result.maxY = b.maxY; }
			if (b.minZ < result.minZ) { result.minZ = b.minZ; }
			if (b.maxZ > result.maxZ) { result.maxZ = b.maxZ; }
		}
		return result;*/
		return BoundingBox();
	}

	void Scene::addLight(Light::SPtr light)
	{
		_lights->push_back(light);
	}

	void Scene::addModel(IModel::SPtr model)
	{
		_models->push_back(model);
	}

	uint32_t Scene::getModelCount() {
		return static_cast<uint32_t>(_renderer->getModelCount());
	}

	IModel::SPtr Scene::getModel(int idx)
	{
		return _models->at(idx);
	}


	void Scene::setCamera(shared_ptr<Camera> camera)
	{
		_camera = camera;
	}
}
