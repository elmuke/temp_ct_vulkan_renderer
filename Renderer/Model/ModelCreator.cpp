//
// Created by Enrique on 28/07/2021.
//

#include "ModelCreator.h"
#include <random>

namespace scraphat::render::vulkan
{
	ModelCreator::ModelCreator()
	{
	}

	int ModelCreator::binSearch(int pointToSearchIdx, MeshElement::SVectorPtr elements)
	{
		int start = 0, end = (int)elements->size();
		int idx;
		while (end > start)
		{
			idx = (start + end) / 2;
			int startIdx = elements->at(idx)->getStartIdx();
			int endIdx = elements->at(idx)->getEndIdx();

			if (startIdx <= pointToSearchIdx && endIdx >= pointToSearchIdx)
				return idx;

			if (startIdx > pointToSearchIdx)
				end = idx - 1;
			else
			if (endIdx < pointToSearchIdx)
				start = idx + 1;
		}
		return start;
	}

	void ModelCreator::setGlobals(shared_ptr<Globals> globals)
	{
		_globals = globals;
	}

	IModel::SVectorPtr ModelCreator::getModels()
	{
		return _models;
	}

	void ModelCreator::setMesh(MultiElementMesh::SPtr mesh)
	{
		_multiMesh = mesh;
	}

	MultiElementMesh::SPtr ModelCreator::getMesh()
	{
		return _multiMesh;
	}

	void ModelCreator::setModel(RENDER_MODEL_TYPE modelType)
	{
		_modelType = modelType;
	}

	void ModelCreator::setTensionValues(float min, float half, float max)
	{
		_tMin = min;
		_tHalf = half;
		_tMax = max;
		_initT = true;
	}

	void ModelCreator::setColorInterpolator(shared_ptr<ColorInterpolation> colorInterpolator)
	{
		_colorInterpolator = colorInterpolator;
	}

	void ModelCreator::setOutputMesh(MODEL_CREATOR_OUTPUT_MESH_TYPE outputMesh)
	{
		_outputMesh = outputMesh;
	}

	InterpolatedColorModel::SVectorPtr ModelCreator::createModels(int amountModels, shared_ptr<vector<int>> amountIdx)
	{
		InterpolatedColorModel::SVectorPtr models = make_shared<vector<shared_ptr<InterpolatedColorModel>>>(amountModels);
		//creating each model in memory
#pragma omp parallel for
		for (int i = 0; i < amountModels; i++)
		{
			//code to add the data to the model
			shared_ptr<InterpolatedColorModel> model;

			model = make_shared<InterpolatedColorModel>(_globals, amountIdx->at(i) * 3, amountIdx->at(i), false);

			//setting the model type
			model->setModelType(_modelType);

			//adding the model
			models->at(i) = model;

			//iterate over enum the MeshElement::TEXTURE_DESCRIPTION..
			//only for consecutives enum!!!!!!!!

			auto element = _multiMesh->getElement(i);
			for (int j = TEXTURE_TYPE::TEXTURE_ALBEDO; j != TEXTURE_TYPE::TEXTURE_AO; j++)
			{
				TEXTURE_TYPE type = (TEXTURE_TYPE)j;

				//TODO: Iterates over the entire textures and put the correct texture..
				auto text = element->getTexture(type, 0);
				if (text != nullptr)
				{
					//setting up the texture format to read from file to albedo textures
					//if (type == TEXTURE_TYPE::TEXTURE_ALBEDO)
					model->setTextureFormat(type, text->getTextureFormat());

					if (text->getTextureType() == TEXTURE_CONFIG::TYPE_COLOR)
					{
						auto color = text->getColor();
						if (type == TEXTURE_TYPE::TEXTURE_ROUGHNESS)
							if (color.r == 0)
							{
								color.r = DEFAULT_ROUGHNESS_VALUE;
								color.g = DEFAULT_ROUGHNESS_VALUE;
								color.b = DEFAULT_ROUGHNESS_VALUE;
								color.a = DEFAULT_ROUGHNESS_VALUE;
							}
						model->setTextureType(type, color.r, color.g, color.b, color.a);
					}
					else
					{
						auto path = text->getPath();
						model->setTextureType(type, path);
					}
				}
				else
				{
					if (type == TEXTURE_TYPE::TEXTURE_ALBEDO)
						model->setTextureType(type, 1.0, 0, 0, 1);

					if (type == TEXTURE_TYPE::TEXTURE_NORMAL_MAP)
						model->setTextureType(type, 0, 0, 0, 0);

					if (type == TEXTURE_TYPE::TEXTURE_METALNESS)
						model->setTextureType(type, 0.0, 0.0, 0.0, 0.0);

					if (type == TEXTURE_TYPE::TEXTURE_ROUGHNESS)
						model->setTextureType(type, 0.0, 0.0, 0.0, 0.0);

					if (type == TEXTURE_TYPE::TEXTURE_MIXING)
						model->setTextureType(type, 0, 0, 0, 0);
				}

			}

			TEXTURE_TYPE type = static_cast<TEXTURE_TYPE>(TEXTURE_TYPE::TEXTURE_AO);
			//auto element = _multiMesh->getElement(0);
			auto text = element->getTexture(type, 0);
			if (text != nullptr)
                model->setTextureType(TEXTURE_TYPE::TEXTURE_AO, text->getColor().r, text->getColor().g, text->getColor().b, text->getColor().a);
			else
                model->setTextureType(TEXTURE_TYPE::TEXTURE_AO, 0, 0, 0, 0);

		}
		return models;
	}

	void ModelCreator::refactorMeshByElement(Mesh::SPtr mesh, InterpolatedColorModel::SVectorPtr models, shared_ptr<MeshData> indexes)
	{
		//setting up the normals and textures
		auto normals = mesh->getNormalTriangleIndexes();
		auto textures = mesh->getTextureTriangleIndexes();
		auto coords = mesh->getMeshCoords();
		auto tension = mesh->getTensionValues();
		auto triangles = mesh->getMeshTriangleIndexes();
		size_t elementQtty = _multiMesh->getElementQtty();

		/********************REFACTORING MESH***************************/
		auto triangleQtty = triangles->size();

//#pragma omp parallel for
		for (int i = 0; i < triangleQtty; i++)
		{
			int idx1, idx2, idx3;

			//_triangleIndex[i] -> will have the number of model to which triangle belong to
			int modelIdx = indexes->triangleIndex->at(i);
			auto model = models->at(modelIdx);
			int modelPosIdx;
			if (elementQtty > 1)
				modelPosIdx = indexes->posIdx->at(i);
			else
				modelPosIdx = i * 3;

			idx1 = triangles->at(i)->idx1;
			idx2 = triangles->at(i)->idx2;
			idx3 = triangles->at(i)->idx3;

			auto vertex1 = coords->at(idx1);
			auto vertex2 = coords->at(idx2);
			auto vertex3 = coords->at(idx3);

			//adding 3 vertices
			model->setPosition(modelPosIdx, vertex1->x, vertex1->y, vertex1->z);
			model->setPosition(modelPosIdx + 1, vertex2->x, vertex2->y, vertex2->z);
			model->setPosition(modelPosIdx + 2, vertex3->x, vertex3->y, vertex3->z);

			//if there is no normal then use the calculated normal
			if (normals->size() == 0)
			{
				model->setNormal(modelPosIdx, indexes->calcNorm->at(idx1).x, indexes->calcNorm->at(idx1).y, indexes->calcNorm->at(idx1).z);
				model->setNormal(modelPosIdx + 1, indexes->calcNorm->at(idx2).x, indexes->calcNorm->at(idx2).y, indexes->calcNorm->at(idx2).z);
				model->setNormal(modelPosIdx + 2, indexes->calcNorm->at(idx3).x, indexes->calcNorm->at(idx3).y, indexes->calcNorm->at(idx3).z);
			}
			else
			{
				//getting the normals in each point..
				auto normal = normals->at(i);
				shared_ptr<Normal> a, b, c;
				a = mesh->getNormalsCoords()->at(normal->idx1);
				b = mesh->getNormalsCoords()->at(normal->idx2);
				c = mesh->getNormalsCoords()->at(normal->idx3);

				model->setNormal(modelPosIdx, a->x, a->y, a->z);
				model->setNormal(modelPosIdx + 1, b->x, b->y, b->z);
				model->setNormal(modelPosIdx + 2, c->x, c->y, c->z);
			}

			//setting up textures
			if (textures->size() > i)
			{
				auto text = textures->at(i);

				if (mesh->getTextureCoords()->size() > text->idx1&&
				    mesh->getTextureCoords()->size() > text->idx2&&
				    mesh->getTextureCoords()->size() > text->idx3)
				{
					auto a = mesh->getTextureCoords()->at(text->idx1);
					auto b = mesh->getTextureCoords()->at(text->idx2);
					auto c = mesh->getTextureCoords()->at(text->idx3);

					model->setTexture(modelPosIdx, a->u, 1 - a->v);
					model->setTexture(modelPosIdx + 1, b->u, 1 - b->v);
					model->setTexture(modelPosIdx + 2, c->u, 1 - c->v);
				}
				else
				{
					model->setTexture(modelPosIdx, 0, 0);
					model->setTexture(modelPosIdx + 1, 0, 0);
					model->setTexture(modelPosIdx + 2, 0, 0);
				}
			}
			else
			{
				model->setTexture(modelPosIdx, 0, 0);
				model->setTexture(modelPosIdx + 1, 0, 0);
				model->setTexture(modelPosIdx + 2, 0, 0);
			}

			if (mesh->getTensionValuesQtty() > 0)
			{
				glm::vec4 rgb1 = glm::vec4(_colorInterpolator->getColor(mesh->getTensionValue(idx1)),1.0f);
				model->setColor(modelPosIdx, rgb1);

				glm::vec4 rgb2 =  glm::vec4(_colorInterpolator->getColor(mesh->getTensionValue(idx2)),1.0f);
				model->setColor(modelPosIdx + 1, rgb2);

				glm::vec4 rgb3 =  glm::vec4(_colorInterpolator->getColor(mesh->getTensionValue(idx3)), 1.0f);
				model->setColor(modelPosIdx + 2, rgb3);
			}

			//calculate the tangents
			model->calcTangent(modelPosIdx, modelPosIdx + 1, modelPosIdx + 2);

			//TODO: CHECK THIS
			if (model->getCreateIndexes())
				model->setFace(modelPosIdx / 3, modelPosIdx, modelPosIdx + 1, modelPosIdx + 2);
		}
	}

	void ModelCreator::refactorMeshToSingle(Mesh::SPtr mesh, InterpolatedColorModel::SVectorPtr models, shared_ptr<MeshData> meshData)
	{
		//setting up the normals and textures
		auto normals = mesh->getNormalTriangleIndexes();
		auto textures = mesh->getTextureTriangleIndexes();
		auto coords = mesh->getMeshCoords();
		auto tension = mesh->getTensionValues();
		auto triangles = mesh->getMeshTriangleIndexes();
		size_t amountMeshes = _multiMesh->getElementQtty();

		/********************REFACTORING MESH***************************/
		auto triangleQtty = triangles->size();

		//only a model for the entire mesh
		auto model = models->at(0);

		//need to create a model for each mesh
		//replicate each point of each triangle once
#pragma omp parallel for
		for (int i = 0; i < triangleQtty; i++)
		{
			int idx1, idx2, idx3;

			idx1 = triangles->at(i)->idx1;
			idx2 = triangles->at(i)->idx2;
			idx3 = triangles->at(i)->idx3;

			auto vertex1 = coords->at(idx1);
			auto vertex2 = coords->at(idx2);
			auto vertex3 = coords->at(idx3);

			int elementIdx = i * 3;

			//adding 3 vertices
			model->setPosition(elementIdx, vertex1->x, vertex1->y, vertex1->z);
			model->setPosition(elementIdx + 1, vertex2->x, vertex2->y, vertex2->z);
			model->setPosition(elementIdx + 2, vertex3->x, vertex3->y, vertex3->z);

			//if there is no normal then use the calculated normal
			if (normals->size() == 0)
			{
				model->setNormal(elementIdx, meshData->calcNorm->at(idx1).x, meshData->calcNorm->at(idx1).y, meshData->calcNorm->at(idx1).z);
				model->setNormal(elementIdx + 1, meshData->calcNorm->at(idx2).x, meshData->calcNorm->at(idx2).y, meshData->calcNorm->at(idx2).z);
				model->setNormal(elementIdx + 2, meshData->calcNorm->at(idx3).x, meshData->calcNorm->at(idx3).y, meshData->calcNorm->at(idx3).z);
			}
			else
			{
				//getting the normals in each point..
				auto normal = normals->at(i);
				shared_ptr<Normal> a, b, c;
				a = mesh->getNormalsCoords()->at(normal->idx1);
				b = mesh->getNormalsCoords()->at(normal->idx2);
				c = mesh->getNormalsCoords()->at(normal->idx3);

				model->setNormal(elementIdx, a->x, a->y, a->z);
				model->setNormal(elementIdx + 1, b->x, b->y, b->z);
				model->setNormal(elementIdx + 2, c->x, c->y, c->z);
			}

			//setting up textures
			if (textures->size() > i)
			{
				auto text = textures->at(i);

				if (mesh->getTextureCoords()->size() > text->idx1&&
				    mesh->getTextureCoords()->size() > text->idx2&&
				    mesh->getTextureCoords()->size() > text->idx3)
				{
					auto a = mesh->getTextureCoords()->at(text->idx1);
					auto b = mesh->getTextureCoords()->at(text->idx2);
					auto c = mesh->getTextureCoords()->at(text->idx3);

					model->setTexture(elementIdx, a->u, 1 - a->v);
					model->setTexture(elementIdx + 1, b->u, 1 - b->v);
					model->setTexture(elementIdx + 2, c->u, 1 - c->v);
				}
				else
				{
					model->setTexture(elementIdx, 0, 0);
					model->setTexture(elementIdx + 1, 0, 0);
					model->setTexture(elementIdx + 2, 0, 0);
				}
			}
			else
			{
				model->setTexture(elementIdx, 0, 0);
				model->setTexture(elementIdx + 1, 0, 0);
				model->setTexture(elementIdx + 2, 0, 0);
			}

			if (mesh->getTensionValuesQtty() > 0)
			{
				glm::vec4 rgb1 = glm::vec4(_colorInterpolator->getColor(mesh->getTensionValue(idx1)),1.0f);
				model->setColor(elementIdx, rgb1);

				glm::vec4 rgb2 =  glm::vec4(_colorInterpolator->getColor(mesh->getTensionValue(idx2)),1.0f);
				model->setColor(elementIdx + 1, rgb2);

				glm::vec4 rgb3 =  glm::vec4(_colorInterpolator->getColor(mesh->getTensionValue(idx3)), 1.0f);
				model->setColor(elementIdx + 2, rgb3);
			}

			model->calcTangent(elementIdx, elementIdx + 1, elementIdx + 2);

			//TODO: CHECK THIS
			if (model->getCreateIndexes())
				model->setFace(elementIdx / 3, elementIdx, elementIdx + 1, elementIdx + 2);
		}
	}

	shared_ptr<vector<glm::vec3>> ModelCreator::computeNormals(Mesh::SPtr mesh)
	{
		auto triangles = mesh->getMeshTriangleIndexes();
		auto normals = mesh->getNormalTriangleIndexes();
		auto coords = mesh->getMeshCoords();

		//creating the vector to return the calculated normals
		shared_ptr<vector<glm::vec3>> calcNorm = make_shared<vector<glm::vec3>>();

		//resizing it to avoid grow up..
		calcNorm->resize(3 * triangles->size());

		//amount indexes
		vector< uint32_t> idx(3 * triangles->size());

		//amount positions
		vector< glm::vec3> pos(3 * triangles->size());
		auto coordQtty = coords->size();
#pragma omp parallel for
		for (int i = 0; i < coordQtty; i++)
		{
			pos[i].x = coords->at(i)->x;
			pos[i].y = coords->at(i)->y;
			pos[i].z = coords->at(i)->z;
		}

		auto triangleSize = triangles->size();

#pragma omp parallel for
		for (int i = 0; i < triangleSize; i++)
		{
			int baseIdx = i * 3;
			idx[baseIdx] = triangles->at(i)->idx1;
			idx[baseIdx + 1] = triangles->at(i)->idx2;
			idx[baseIdx + 2] = triangles->at(i)->idx3;
		}

		//TODO: will be used DirectXMesh for linux..
//		ComputeNormals(idx.data(), triangleSize, pos.data(), 3 * triangleSize, CNORM_WEIGHT_BY_AREA, calcNorm->data());

		return calcNorm;
	}

	void ModelCreator::createFullModel()
	{
		//second approach (no need for index, but there are here to remove it depending of the choice)
		//replicating vertex for each triangle, AV = amount of vertex = amount of indexes..
		//this approach is needed when there is more than 1 texture for the same vertex..
		//the vertex shader will be executed AV times..
		/*REPLICATING VERTEX*/
		auto mesh = _multiMesh->getMesh();

		size_t elementQtty = _multiMesh->getElementQtty();

		if (elementQtty == 0)
			return;

		InterpolatedColorModel::SVectorPtr models;
		if (_outputMesh == MODEL_CREATOR_OUTPUT_MESH_TYPE::MESH_BY_ELEMENT)
		{
			shared_ptr<MeshData> indexes = make_shared<MeshData>();

			//amount of indexes for each element to avoid to make the vector grow and reserve
			//the memory at beginning, will improve performance
			indexes->amountIdx = make_shared<vector<int>>(elementQtty);

			//bitmap to identify each triangle what element is part of (avoid vector grow)
			indexes->triangleIndex = make_shared<vector<unsigned char>>(mesh->getMeshTriangleIdxQtty());

			//to get the position on the model and be parallelizable
			indexes->posIdx = make_shared<vector<int>>(mesh->getMeshTriangleIdxQtty());


			/********************CREATING IDX MAP OF ELEMENTS PER TRIANGLE*************************/
			//setting up the triangles
			auto triangles = mesh->getMeshTriangleIndexes();
			auto triangleQtty = triangles->size();
			if (elementQtty > 1)
			{
#pragma omp parallel for
				for (int i = 0; i < triangleQtty; i++)
				{
					auto triangle = triangles->at(i);
					//to find the triangle to which element belong to..
					int elementIdx1 = binSearch(triangle->idx1, _multiMesh->getElements());
#ifdef DEBUG
					int elementIdx2 = binSearch(triangle->idx2, _multiMesh->getElements());
					int elementIdx3 = binSearch(triangle->idx3, _multiMesh->getElements());

					if (elementIdx1 != elementIdx2 || elementIdx3 != elementIdx2 || elementIdx3 != elementIdx1)
					{
						throw "ModelCreator::createFullModel(): Triangle shares vertex in different elements";
					}
#endif
					indexes->triangleIndex->at(i) = (unsigned char)elementIdx1;
				}

				for (int i = 0; i < triangleQtty; i++)
				{
					auto triangle = indexes->triangleIndex->at(i);
					indexes->posIdx->at(i) = indexes->amountIdx->at(triangle);
					indexes->amountIdx->at(triangle) += 3;
				}
			}
			else
			{
				//memset(indexes->triangleIndex->data(), indexes->triangleIndex->size());
				indexes->amountIdx->at(0) = (int)triangleQtty * 3;
			}

			//TODO: calculate normals
			//to calculate the normals of the geometry if it is missing
			if (mesh->getNormalTriangleIndexes()->size() == 0)
				indexes->calcNorm = computeNormals(mesh);

			models = createModels(elementQtty, indexes->amountIdx);

			//refactoring the mesh
			refactorMeshByElement(mesh, models, indexes);
		}
		else
		{
			shared_ptr<MeshData> indexes = make_shared<MeshData>();

			indexes->amountIdx = make_shared<vector<int>>(1);

			auto triangles = mesh->getMeshTriangleIndexes();
			auto triangleQtty = triangles->size();

			indexes->amountIdx->at(0) = (int)triangleQtty * 3;

			//to calculate the normals of the geometry if it is missing
			if (mesh->getNormalTriangleIndexes()->size() == 0)
				indexes->calcNorm = computeNormals(mesh);

			models = createModels(1, indexes->amountIdx);

			refactorMeshToSingle(mesh, models, indexes);

		}

		_models = make_shared<vector<shared_ptr<IModel>>>(models->size());
		for (int i = 0; i < models->size(); i++)
			_models->at(i) = models->at(i);
	}
}