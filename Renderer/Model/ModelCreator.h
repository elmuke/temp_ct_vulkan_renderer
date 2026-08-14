//
// Created by Enrique on 28/07/2021.
//

#ifndef VULKAN_RENDERER_MODELCREATOR_H
#define VULKAN_RENDERER_MODELCREATOR_H
#pragma once
#include <memory>
#include <vector>
#include <Core/Globals.h>
#include <Renderer/Color/ColorInterpolation.h>
#include "IModel.h"
#include "../../DataStructure/Mesh/MultiElementMesh.h"
#include "InterpolatedColorModel.h"
#include <Def/MODEL_CREATOR_OUTPUT_MESH_TYPE.h>


using namespace std;

namespace scraphat::render::vulkan
{
	/*
	    Only works with mesh of 1 element (simplified mesh)
	*/
	class ModelCreator
	{
	public:

		ModelCreator();

		void setGlobals(shared_ptr<Globals> globals);

		IModel::SVectorPtr getModels();

		void setMesh(MultiElementMesh::SPtr mesh);

		MultiElementMesh::SPtr getMesh();

		void setModel(RENDER_MODEL_TYPE modelType);

		/*create interpolated model:
		Layout(5 layout):
		"POSITION", DXGI_FORMAT_R32G32B32_FLOAT;
		"NORMAL", DXGI_FORMAT_R32G32B32_FLOAT
		"TEXCOORD", DXGI_FORMAT_R32G32_FLOAT
		"TANGENT", DXGI_FORMAT_R32G32B32A32_FLOAT
		"COLOR", DXGI_FORMAT_R32G32B32A32_FLOAT
		*/
		void createFullModel();
		void setTensionValues(float min, float half, float max);
		void setColorInterpolator(shared_ptr<ColorInterpolation> colorInterpolator);

		void setOutputMesh(MODEL_CREATOR_OUTPUT_MESH_TYPE outputMesh);

	private:
		struct MeshData
		{
			//amount of indexes for each element to avoid to make the vector grow and reserve
			//the memory at beginning, will improve performance
			shared_ptr<vector<int>> amountIdx;

			//bitmap to identify each triangle what element is part of (avoid vector grow)
			shared_ptr <vector<unsigned char>> triangleIndex;

			//to get the position on the model and be parallelizable
			shared_ptr <vector<int>> posIdx;

			//to store calculate normals
			shared_ptr<vector<glm::vec3>> calcNorm;
		};

		MultiElementMesh::SPtr _multiMesh = nullptr;

		IModel::SVectorPtr _models = nullptr;

		RENDER_MODEL_TYPE _modelType = RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX;

		shared_ptr<ColorInterpolation> _colorInterpolator = nullptr;

		bool _initT = false;
		float _tMin = 0, _tHalf = 0.5, _tMax = 1;

		shared_ptr<Globals> _globals = nullptr;

		MODEL_CREATOR_OUTPUT_MESH_TYPE _outputMesh = MODEL_CREATOR_OUTPUT_MESH_TYPE::MESH_BY_ELEMENT;

		/*
		Binary search:
		search "pointToSearchIdx" into "elements" and return the index of the element containing this index
		*/
		int binSearch(int pointToSearchIdx, MeshElement::SVectorPtr elements);

		//creates 'amountModels' putting its textures, amount elements, and many parameters more..
		InterpolatedColorModel::SVectorPtr createModels(int amountModels, shared_ptr<vector<int>> amountIdx);

		//refactor a mesh separating each element by its own mesh
		void refactorMeshByElement(Mesh::SPtr mesh, InterpolatedColorModel::SVectorPtr models, shared_ptr<MeshData> indexes);

		//create a unique mesh by each original mesh
		void refactorMeshToSingle(Mesh::SPtr mesh, InterpolatedColorModel::SVectorPtr models, shared_ptr<MeshData> indexes);

		//to calculate the normals of the geometry if it is missing
		shared_ptr<vector<glm::vec3>> computeNormals(Mesh::SPtr mesh);


	};
}


#endif //VULKAN_RENDERER_MODELCREATOR_H
