//
// Created by Enrique on 27/07/2021.
//
#include "IRenderer.h"

#include <utility>

namespace scraphat::render::vulkan
{
	IRenderer::IRenderer(shared_ptr<Globals> globals)
	{
		_renderParams.a = 0;
		_renderParams.b = 0.2;
		_renderParams.exposure = 5.0f;
		_models = make_shared<vector<shared_ptr<IModel>>>();
		_lights = make_shared<vector<shared_ptr<Light>>>();
		_globals = globals;
	}

	void IRenderer::setGlobals(shared_ptr <Globals> globals)
	{
		_globals = globals;
	}

	void IRenderer::addModel(const IModel::SPtr& model)
	{
		_models->push_back(model);
	}

	void IRenderer::setModels(IModel::SVectorPtr models)
	{
		_models = models;
	}

	IModel::SVectorPtr IRenderer::getModels()
	{
		return _models;
	}

	void IRenderer::setTextureLibrary(shared_ptr<vector<vk::ImageView>> textures)
	{
		_texturesLib = textures;
	}

	/*void IRenderer::removeModel(IModel::SPtr model)
	{
		if (_mapModels.find(model->getId()) != _mapModels.end())
			_mapModels.erase(model->getId());
	}

	void IRenderer::removeModel(size_t id)
	{
		if (_mapModels.find(id) != _mapModels.end())
			_mapModels.erase(id);
	}*/

	size_t IRenderer::getModelCount()
	{
		return _models->size();
	}


	void IRenderer::setCamera(shared_ptr <Camera> camera)
	{
		_camera = camera;
	}

	void IRenderer::addLight(const Light::SPtr& light)
	{
		_lights->push_back(light);
	}

	void IRenderer::setLights(Light::SVectorPtr lights)
	{
		_lights = lights;
	}

	Light::SVectorPtr IRenderer::getLights()
	{
		return _lights;
	}

	/*void IRenderer::removeLight(Light::SPtr light)
	{
		if (_lights.find(light->getId()) != _lights.end())
			_lights.erase(light->getId());
	}

	void IRenderer::removeLight(size_t id)
	{
		if (_lights.find(id) != _lights.end())
			_lights.erase(id);
	}*/

	size_t IRenderer::getLightCount()
	{
		return _lights->size();
	}

	void IRenderer::setBackgroundColor(float r, float g, float b, float a)
	{
		_backgroundColor = {r, g, b, a};
	}

	void IRenderer::setAmbientLight(float r, float g, float b, float a)
	{
		_ambientLight = {r, g, b, a};
	}

	void IRenderer::setJPGQuality(int quality)
	{
		_jpgQuality = quality;
	}

	glm::vec4 IRenderer::getAmbientLight()
	{
		return _ambientLight;
	}

	void IRenderer::setDefaultWorldMatrix(glm::mat4x4 matrix)
	{
		_worldMatrixDefault = matrix;
	}

	void IRenderer::setRenderParams(float attenuationA, float attenuationB, float exposure, float ambientIntensity,
	                                float exposureV2)
	{
		_renderParams.a = attenuationA;
		_renderParams.b = attenuationB;
		_renderParams.exposure = exposure;
		_renderParams.ambientIntensity = ambientIntensity;
	}



	uint32_t IRenderer::getWidth() const
	{
		return _width;
	}

	uint32_t IRenderer::getHeight() const
	{
		return _height;
	}

    void IRenderer::setRecordImages(bool recordImages)
    {
	    _recordImages = recordImages;
    }

    void IRenderer::recordImages(int amountImages)
    {
        _amountImagesToRecord = amountImages;
        _recordImages = true;

        _imagesToExport = make_shared<vector<shared_ptr<RecordedImageExport>>>();
        _imagesToExport->reserve(_amountImagesToRecord);
    }

    void IRenderer::flush()
    {
        _globals->getCore()->vkDevice.waitIdle();
    }

    void IRenderer::setScreenRenderType(SCREEN_RENDER_TYPE screenRender)
    {
        _screenRenderType = screenRender;
    }

    shared_ptr<vector<shared_ptr<RecordedImageExport>>> IRenderer::getRenderedImages()
    {
        return _imagesToExport;
    }


    /*void IRenderer::setRenderVP(int idx)
	{
		_dxRender->setRenderVP(idx);
	}

	void IRenderer::setViewPorts(vector <D3D11_VIEWPORT> viewPorts)
	{
		_dxRender->setViewPorts(viewPorts);
	}*/

	void IRenderer::setHeight(int height)
	{
	    if (_height != height)
        {
            _height = height;
            _dirtyDimensions = true;
        }
	}

	void IRenderer::setWidth(int width)
	{
        if (_width != width)
        {
            _width = width;
            _dirtyDimensions = true;
        }
	}
}

