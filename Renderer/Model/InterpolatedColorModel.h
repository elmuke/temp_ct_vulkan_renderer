//
// Created by Enrique on 19/07/2021.
//

#ifndef VULKAN_RENDERER_INTERPOLATEDCOLORMODEL_H
#define VULKAN_RENDERER_INTERPOLATEDCOLORMODEL_H

#include "TextureModelBase.h"
#include <Factory/IResourceFactory.h>
#include <Vertex/InterpolatedColorVertex.h>
#include <Math/TangentCalculator.h>
#include <iostream>

namespace scraphat::render::vulkan
{
    /*
		Model to create a mesh with interpolated colors
		Need 1 color for each vertex
    */
	class InterpolatedColorModel: public TextureModelBase
	{
	public:

		typedef shared_ptr<vector<shared_ptr<InterpolatedColorModel>>> SVectorPtr;

		//contructor
		InterpolatedColorModel(shared_ptr<Globals> globals, uint32_t vertexCount, uint32_t faceCount, bool createIndexes = true);

		//add a vertex with
		//pos = {x,y,z}
		//normal = {nx,ny,nz}
		//text = {u,v}
		//tangent = {tx,ty,tz}
		void setVertex(uint32_t index, float x, float y, float z, float nx, float ny, float nz, float u, float v, float tx, float ty, float tz);

		void setVertex(uint32_t idx, InterpolatedColorVertex v);

		//return the vertex in position "index"
		InterpolatedColorVertex getVertex(uint32_t index);

		//override setPosition
		void setPosition(uint32_t index, float x, float y, float z);

		//override setTexture
		void setTexture(uint32_t index, float u, float v);

		//override setNormal
		void setNormal(uint32_t index, float nx, float ny, float nz);

		//set the tangent for index
		void setTangent(uint32_t index, float tx, float ty, float tz);

		void setNormalMap(string texturePath);

		void setNormalMap(float r, float g, float b, float a);

		void setColor(uint32_t index, float r, float g, float b, float a);

		void setColor(uint32_t index, glm::vec4 color);

		/*void setTextureType(TEXTURE_TYPE type, float r, float g, float b, float a);

		void setTextureType(TEXTURE_TYPE type, string path);*/

		//to calculate the tangent in u v coordinates
		void calcTangent(uint32_t idx1, uint32_t idx2, uint32_t idx3);

		~InterpolatedColorModel();

	protected:
		//to save vertex array
		vector<InterpolatedColorVertex> _vertex;

		bool alreadyInit = false;

		void calculateBoundingBox();

		// Builds the resources needed for rendering
		// ResourceFactory* factory: Factory that will build all resources we require
		void buildResources(shared_ptr<TextureLibraryCreator> texturesLib);
	};
}

#endif //VULKAN_RENDERER_INTERPOLATEDCOLORMODEL_H
