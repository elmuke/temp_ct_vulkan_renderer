#pragma once
#include "Mesh/MeshManager.h"
#include "Texture/MaterialManager.h"
using namespace std;

class Data
{
private:
	MeshManager::SPtr _meshMan;
	MaterialManager::SVectorPtr _matManV;

public:
	typedef shared_ptr<Data> SPtr;

	Data();

	void setMeshManager(MeshManager::SPtr meshM);

	MeshManager::SPtr getMeshManager();

	void setMaterialManager(int idx, MaterialManager::SPtr meshM);

	MaterialManager::SPtr getMaterialManager(int idx);
};