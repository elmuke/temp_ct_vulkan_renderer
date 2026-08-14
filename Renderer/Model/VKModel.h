//
// Created by Enrique on 7/8/2021.
//

#ifndef VULKAN_RENDERER_VKMODEL_H
#define VULKAN_RENDERER_VKMODEL_H
#include <vulkan/vulkan.hpp>
#include <Core/Globals.h>
#include <vk_mem_alloc.h>
#include <Model/ModelTextures.h>
#include <Mesh/mesh_enums.h>
#include <Def/BufferType.h>
#include <ResourcesManager/TextureLibraryCreator.h>

namespace scraphat::render::vulkan
{
    class VKModel
    {
    public:
	    typedef unordered_map<int, ModelTextures> TexturesType;
	    typedef shared_ptr<TexturesType> TexturesTypePtr;

        VKModel(shared_ptr<Globals> global, bool useModelPushConstants = true);

        void buildTextures(shared_ptr<TextureLibraryCreator> texturesLib);

	    template <typename T>
        void buildVertexBuffer(T *data, uint32_t numVerts);

        AllocatedBuffer getVertexBuffer();

	    VKModel::TexturesTypePtr getTextures();

	    unsigned int getSizeofVertexBuffer();

	    void setFacesQtty(int faces);

	    int getFacesQtty();

	    void setAOBaseColor(glm::vec4 color);
	    glm::vec4 getAOBaseColor();

	    void setExposure(float exposure);
	    float getExposure();

	    void setProjections(shared_ptr<Projections> projections);
	    shared_ptr<Projections> getProjections();

        void updateViewMatrix(glm::mat4x4 view);

        void updateViewProjections(glm::mat4x4 proj);

        void updateViewWorld(glm::mat4x4 world);

	    /*
		textureType:
		TEXTURE_COLOR_IMAGE
		TEXTURE_LIBRARY_NORMAL_MAP_SLOT
		defined in Renderer.h

		path: path of texture
		samplerDesc: Sampler description to create the sampler for this texture
		*/

	    void putTexture(TEXTURE_TYPE type, const string& path);

	    void putTexture(TEXTURE_TYPE type, float r, float g, float b, float a);

	    void putTexture(TEXTURE_TYPE type, glm::vec4 color);

	    void putTextureLoaderFormat(TEXTURE_TYPE type, TEXTURE_FORMAT format);

	    ModelTextures getTexture(TEXTURE_TYPE type);

	    shared_ptr<ModelPushConstants> getTexturePushConstants();

	    void buildExposure();

    private:
        shared_ptr<Globals> _globals;

        AllocatedBuffer _vertexBuffer;

	    TexturesTypePtr _textures;

	    int _facesToDraw;

	    glm::vec4 _aoColor;

	    float _exposure;

	    unsigned int _sizeofVB;

        shared_ptr<Projections> _projections = nullptr;

	    //the texture indices in the library
	    shared_ptr<ModelPushConstants> _textureConstants;


    };
}


#endif //VULKAN_RENDERER_VKMODEL_H
