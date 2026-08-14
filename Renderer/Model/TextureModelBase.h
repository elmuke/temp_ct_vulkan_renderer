//
// Created by Enrique on 19/07/2021.
//

#ifndef VULKAN_RENDERER_TEXTUREMODELBASE_H
#define VULKAN_RENDERER_TEXTUREMODELBASE_H
#include <glm/glm.hpp>
#include <Core/Globals.h>
#include <vulkan/vulkan.hpp>
#include <Mesh/mesh_enums.h>
#include "IModel.h"

namespace scraphat::render::vulkan
{
/*
    Base class for all textured model
    It is possible store:
    1 texture for color
    1 texture for normal mapping
    1 color in case of not use texture for color
    @TODO: improve the class to allow any quantity of texturesIdx or colors..
*/
	class TextureModelBase : public IModel
	{
	public:
		//vertexCount: amount of vertex
		//faceCount: amount of faces(triangles)
		//amountFields: Amount of layout of data to pass to the render like:
		//{ "POSITION", DXGI_FORMAT_R32G32B32_FLOAT, 12, D3D11_INPUT_PER_VERTEX_DATA }
		TextureModelBase(shared_ptr<Globals> globals, uint32_t vertexCount, uint32_t faceCount, bool createIndexes = true);

		void putSamplerToTexture(TEXTURE_TYPE type, string path, vk::SamplerCreateInfo samplerDesc);

		void setAlbedo(float r, float g, float b, float a);

		void setAlbedo(string texturePath);

		void setAlbedo(glm::vec4 color);

		void setTextureType(TEXTURE_TYPE type, float r, float g, float b, float a);

		void setTextureType(TEXTURE_TYPE type, string path);

		void setTextureFormat(TEXTURE_TYPE type, TEXTURE_FORMAT format);

		void setModelType(RENDER_MODEL_TYPE type);

		void setAOBaseColor(glm::vec4 ao);

		void setAOBaseColor(float r, float g, float b, float a);

		glm::vec4 getAOBaseColor();

		//set position for the vertex:
		//index: index of the vertex
		//x,y,z: 3D position
		virtual void setPosition(uint32_t index, float x, float y, float z) = 0;

		//set texture coordinates for the vertex:
		//index: index of the vertex
		//u,v: UV coordinates
		virtual void setTexture(uint32_t index, float u, float v) = 0;

		//set Normal for the vertex:
		//index: index of the vertex
		//x,y,z: Normal vector
		virtual void setNormal(uint32_t index, float nx, float ny, float nz) = 0;

		//to calculate the tangent in u v coordinates
		virtual void calcTangent(uint32_t idx1, uint32_t idx2, uint32_t idx3) = 0;

	protected:
		glm::vec4 _aoColor = {};
	};
}
#endif //VULKAN_RENDERER_TEXTUREMODELBASE_H
