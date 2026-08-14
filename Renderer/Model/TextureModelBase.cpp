//
// Created by Enrique on 19/07/2021.
//
#include "TextureModelBase.h"

#include <utility>
namespace scraphat::render::vulkan
{
	TextureModelBase::TextureModelBase(shared_ptr<Globals> globals, uint32_t vertexCount, uint32_t faceCount, bool createIndexes) :
			IModel(std::move(globals), vertexCount, faceCount, createIndexes)
	{
	}

	void TextureModelBase::setTextureType(TEXTURE_TYPE type, float r, float g, float b, float a)
	{
		_model->putTexture(type, r, g, b, a);
	}

	void TextureModelBase::setTextureType(TEXTURE_TYPE type, string path)
	{
		_model->putTexture(type, std::move(path));
	}

	void TextureModelBase::setTextureFormat(TEXTURE_TYPE type, TEXTURE_FORMAT format)
	{
		_model->putTextureLoaderFormat(type, format);
	}

	void TextureModelBase::setModelType(RENDER_MODEL_TYPE type)
	{
		_modelType = type;
	}

	void TextureModelBase::setAOBaseColor(glm::vec4 ao)
	{
		_model->setAOBaseColor(ao);
	}

	void TextureModelBase::setAOBaseColor(float r, float g, float b, float a)
	{
		_model->setAOBaseColor(glm::vec4(r, g, b, a));
	}

	glm::vec4 TextureModelBase::getAOBaseColor()
	{
		return _model->getAOBaseColor();
	}

	void TextureModelBase::setAlbedo(float r, float g, float b, float a)
	{
		_model->putTexture(TEXTURE_TYPE::TEXTURE_ALBEDO, r, g, b, a);
	}

	void TextureModelBase::setAlbedo(string texturePath)
	{
		_model->putTexture(TEXTURE_TYPE::TEXTURE_ALBEDO, std::move(texturePath));
	}

	void TextureModelBase::setAlbedo(glm::vec4 color)
	{
		_model->putTexture(TEXTURE_TYPE::TEXTURE_ALBEDO, color.x, color.y, color.z, color.w);
	}

}