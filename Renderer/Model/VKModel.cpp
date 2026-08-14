//
// Created by Enrique on 7/8/2021.
//

#include <Factory/VKFactory.h>

#include "VKModel.h"
#include <Utils/ColorConversion.h>
#include <Vertex/InterpolatedColorVertex.h>
#include <Vertex/BackgroundVertex.h>

#include <utility>

namespace scraphat::render::vulkan
{

    VKModel::VKModel(shared_ptr<Globals> global, bool useModelPushConstants)
    {
        _globals = std::move(global);
        _textures = make_shared<TexturesType>();
        _projections = make_shared<Projections>();
        if (useModelPushConstants)
            _textureConstants = make_shared<ModelPushConstants>();
        else
            _textureConstants = nullptr;
    }

	template <typename T>
    void VKModel::buildVertexBuffer(T* verts, uint32_t numVerts)
    {
        auto factory = make_shared<VKFactory>(_globals->getCore(), true);
        _sizeofVB = sizeof(T);
	    _vertexBuffer = factory->buildVertexBuffer(verts, sizeof(T), numVerts);
    }

    void VKModel::buildTextures(shared_ptr<TextureLibraryCreator> texturesLib)
    {
        //build the texturesIdx...
        //texture manager will be the owner of textures
        auto factory = make_shared<VKFactory>(_globals->getCore(), false);
        TexturesType::iterator it = _textures->begin();

        //texture manager
        shared_ptr<VKTextureManager> textMan = _globals->getResources()->getTextureManager();
        shared_ptr<VKSamplerManager> sampMan = _globals->getResources()->getSamplerManager();

        while (it != _textures->end())
        {
            //the texture have only a color
            if (it->second.path.length() == 0)
            {
                glm::vec4 color, rgbColor;
                color = it->second.color;

                //check if texture type is SRGB or RGB to convert to RGB
                if (it->second.loadTextureFormat == TEXTURE_FORMAT::TEXTURE_SRGB)
                    rgbColor = ColorConversion::convertSRGBtoRGB(color);
                else
                    rgbColor = color;

                //if the texture exist then use it
                if (textMan->exist(color))
                {
                    it->second.texture = textMan->getImageView(color);
                }
                else
                {
                    //creating texture of a single color
                    it->second.texture = textMan->buildTextureFromColor(rgbColor, color);
                }
            }
            else
            {
                //if the texture exist then use it
                if (textMan->exist(it->second.path))
                    it->second.texture = textMan->getImageView(it->second.path);
                else
                {
                    //building texture
                    //check if texture type is SRGB or RGB to convert to RGB
                    if (it->second.loadTextureFormat == TEXTURE_FORMAT::TEXTURE_SRGB)
                        it->second.texture = textMan->buildTextureFromFile(it->second.path.c_str(),
                                                                            vk::Format::eR8G8B8A8Srgb);
                    else
                        it->second.texture = textMan->buildTextureFromFile(it->second.path.c_str(),
                                                                            vk::Format::eR8G8B8A8Unorm);
                }
            }
            it++;
        }

        //fill the texture constant indexes
        it = _textures->begin();
        while (it != _textures->end())
        {
            //the texture have only a color
            if (it->second.path.length() == 0)
                _textureConstants->texturesIdx[it->first] = texturesLib->getTexturePos(it->second.color);
            else
                _textureConstants->texturesIdx[it->first] = texturesLib->getTexturePos(it->second.path);
            ++it;
        }

    }

    AllocatedBuffer VKModel::getVertexBuffer()
	{
    	return _vertexBuffer;
	}

    VKModel::TexturesTypePtr VKModel::getTextures()
    {
        return _textures;
    }

	unsigned int VKModel::getSizeofVertexBuffer()
	{
		return _sizeofVB;
	}

	void VKModel::setFacesQtty(int faces)
	{
		_facesToDraw = faces;
	}

	int VKModel::getFacesQtty()
	{
		return _facesToDraw;
	}

	void VKModel::setAOBaseColor(glm::vec4 color)
	{
		_aoColor = color;
	}

	glm::vec4 VKModel::getAOBaseColor()
	{
		return _aoColor;
	}

	void VKModel::setExposure(float exposure)
	{
		_exposure = exposure;
	}

	float VKModel::getExposure()
	{
		return _exposure;
	}

    void VKModel::updateViewMatrix(glm::mat4x4 view)
    {
        _projections->view = view;
    }

    void VKModel::updateViewProjections(glm::mat4x4 proj)
    {
        _projections->projection = proj;
    }

    void VKModel::updateViewWorld(glm::mat4x4 world)
    {
        _textureConstants->world = world;
    }

    void VKModel::setProjections(shared_ptr<Projections> projections)
    {
        _projections = std::move(projections);
    }

    shared_ptr<Projections> VKModel::getProjections()
    {
        return _projections;
    }

    void VKModel::putTextureLoaderFormat(TEXTURE_TYPE type, TEXTURE_FORMAT format)
	{
            //find the texture
            TexturesType::iterator it = _textures->find(type);

            //if texture "type" do exist then init the loadTextureFormat
            if (it != _textures->end())
                it->second.loadTextureFormat = format;
            else
            {

                //if texture "type" do not exist then create an object and insert it
                ModelTextures ts;
                ts.loadTextureFormat = format;
                pair<int, ModelTextures> pair(type, ts);
                _textures->insert(pair);

            }
	}

	ModelTextures VKModel::getTexture(TEXTURE_TYPE type)
	{
		return _textures->at(type);
	}

	void VKModel::putTexture(TEXTURE_TYPE type, const string& path)
	{
        TexturesType::iterator it = _textures->find(type);
        if (it != _textures->end())
        {
            it->second.path = path;
        }
        else
        {
            ModelTextures ts;
            ts.path = path;
            pair<int, ModelTextures> pair(type, ts);
            _textures->insert(pair);
        }
	}

	void VKModel::putTexture(TEXTURE_TYPE type, float r, float g, float b, float a)
	{
        TexturesType::iterator it = _textures->find(type);
        if (it != _textures->end())
        {
            it->second.path = "";
            it->second.color = glm::vec4({r, g, b, a});
        }
        else
        {
            ModelTextures ts;
            ts.color = glm::vec4({r, g, b, a});
            pair<int, ModelTextures> pair(type, ts);
            _textures->insert(pair);
        }
	}

	void VKModel::putTexture(TEXTURE_TYPE type, glm::vec4 color)
	{
        TexturesType::iterator it = _textures->find(type);
        if (it != _textures->end())
        {
            it->second.color = color;
        }
        else
        {
            ModelTextures ts;
            ts.color = color;
            pair<int, ModelTextures> pair(type, ts);
            _textures->insert(pair);
        }
	}

	shared_ptr<ModelPushConstants> VKModel::getTexturePushConstants()
	{
    	return _textureConstants;
	}

    void VKModel::buildExposure()
    {
        _textureConstants->exposure = _exposure;
    }

	/********************** No need to call this DXModelFunction() function,*************************/
	/********************** it's just to avoid link error on instantiate templates. *****************/
	void VKModelFunction()
	{
		VKModel m(nullptr);
		m.buildVertexBuffer<InterpolatedColorVertex>(new InterpolatedColorVertex(), 1);
        m.buildVertexBuffer<glm::vec3>(new glm::vec3(), 1);
        m.buildVertexBuffer<BackgroundVertex>(new BackgroundVertex(),1);
	}
}