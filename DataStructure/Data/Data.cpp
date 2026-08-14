#include "Data.h"

Data::Data()
{
	_meshMan = make_shared<MeshManager>();
	_matManV = make_shared<vector<shared_ptr<MaterialManager>>>();
}

void Data::setMeshManager(MeshManager::SPtr meshM)
{
	_meshMan = meshM;
}

MeshManager::SPtr Data::getMeshManager()
{
	return _meshMan;
}

void Data::setMaterialManager(int idx, MaterialManager::SPtr matMan)
{
	while (idx >= _matManV->size())
		_matManV->push_back(nullptr);

	_matManV->at(idx) = matMan;
}

MaterialManager::SPtr Data::getMaterialManager(int idx)
{
	return _matManV->at(idx);
}
