#include "MeshManager.h"


MeshManager::MeshManager()
{
	_meshes = make_shared<vector<MultiElementMesh::SPtr>>();
}

void MeshManager::addMesh(MultiElementMesh::SPtr mesh)
{
	_meshes->push_back(mesh);
	_meshIdIdx[mesh->getMesh()->getId()] = (int)_meshes->size() - 1;
}

MultiElementMesh::SPtr MeshManager::getMesh(int index)
{
	return _meshes->at(index);
}

size_t MeshManager::getMeshQtty()
{
	return _meshes->size();
}

MultiElementMesh::SVectorPtr MeshManager::getMeshes()
{
	return _meshes;
}

int MeshManager::getMeshIdx(int id)
{
	if (_meshIdIdx.find(id) != _meshIdIdx.end())
		return _meshIdIdx[id];
	else
		return -1;
}