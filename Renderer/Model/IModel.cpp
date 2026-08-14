
#include "IModel.h"
#include <stdexcept>
#include <utility>


namespace scraphat::render::vulkan
{

	IModel::IModel(shared_ptr<Globals> globals, uint32_t vertexCount, uint32_t faceCount, bool createIndexes) :
			_vertexCount(vertexCount),
			_faceCount(faceCount)
	{
		_globals = std::move(globals);
		_createIndexes = createIndexes;
		_model = make_shared<VKModel>(_globals);
		if (_createIndexes)
			_indexes.resize(_faceCount * 3);

	}

    void IModel::setExposure(float exposure)
    {
        _exposure = exposure;
        _model->setExposure(_exposure);
    }

	size_t IModel::getId() const
	{
		return _id;
	}

	void IModel::setTwoSidedRender(bool twoSided)
	{
		_twoSidedRender = twoSided;
	}

	bool IModel::getTwoSidedRender() const
	{
		return _twoSidedRender;
	}

	void IModel::updateViewMatrix(glm::mat4x4 view)
	{
	    _model->updateViewMatrix(view);
	}

    void IModel::updateViewWorld(glm::mat4x4 world)
    {
        _model->updateViewWorld(world);
    }

	void IModel::updateViewProjections(glm::mat4x4 proj)
	{
	    _model->updateViewProjections(proj);
	}

	void IModel::setFace(uint32_t index, uint32_t a, uint32_t b, uint32_t c)
	{
		if (index >= _faceCount) throw std::out_of_range("Index out of range");
		int idx = index * 3;
		_indexes[idx] = a;
		_indexes[idx + 1] = b;
		_indexes[idx + 2] = c;
	}

	Face IModel::getFace(uint32_t index)
	{
		if (index >= _faceCount) throw std::out_of_range("Index out of range");
		uint32_t idx = index * 3;
		return Face(_indexes[idx], _indexes[idx + 1], _indexes[idx + 2]);
	}

	void IModel::setMeshIdx(size_t meshIdx)
	{
		_originalMeshIdx = meshIdx;
	}

	size_t IModel::getMeshIdx() const
	{
		return _originalMeshIdx;
	}

	bool IModel::getCreateIndexes() const
	{
		return _createIndexes;
	}


	// Return the vertex count of the model
	uint32_t IModel::getVertexCount() const
	{
		return _vertexCount;
	}

	uint32_t IModel::getFaceCount()
	{
		return _faceCount;
	}

	shared_ptr<VKModel> IModel::getModel()
	{
		return _model;
	}

	RENDER_MODEL_TYPE IModel::getModelType()
	{
		return _modelType;
	}

	void IModel::setRenderModelType(RENDER_MODEL_TYPE renderModel)
	{
		_modelType = renderModel;
	}

	BoundingBox IModel::getBoundingBox()
	{
		calculateBoundingBox();
		return _boundingBox;
	}


	void IModel::build(shared_ptr<TextureLibraryCreator> texturesLib)
	{
		if (!_builtResources)
		{
			_builtResources = true;

			buildResources(texturesLib);
		}
	}

}