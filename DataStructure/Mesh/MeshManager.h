#pragma once
#include "MultiElementMesh.h"
#include <vector>
#include <memory>
#include <unordered_map>
using namespace std;

/*
class to manage the Meshes..
*/
class MeshManager
{
private:
	MultiElementMesh::SVectorPtr _meshes;
	unordered_map<int, int> _meshIdIdx;

public:
	MeshManager();

	typedef shared_ptr<MeshManager> SPtr;

	//add a mesh
	void addMesh(MultiElementMesh::SPtr mesh);

	//return a mesh
	MultiElementMesh::SPtr getMesh(int index);

	//return all meshes
	MultiElementMesh::SVectorPtr getMeshes();

	//return the id for the mesh
	int getMeshIdx(int id);

	//return the amount of meshes
	size_t getMeshQtty();
};

