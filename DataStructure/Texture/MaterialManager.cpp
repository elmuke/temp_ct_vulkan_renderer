#include "MaterialManager.h"

MaterialManager::MaterialManager()
{
	_slots = make_shared<SlotManager>();

	//to material definitions
	_materialDef = make_shared<vector<Material::SPtr>>();

	_materialSize = 0;
}

SlotManager::SPtr MaterialManager::getSlotManager()
{
	return _slots;
}

Material::SPtr MaterialManager::getMaterialById(int id)
{
	if (_materialIdx.find(id) == _materialIdx.end())
		return nullptr;

	int idx = _materialIdx[id];
	return _materialDef->at(idx);
}

Material::SPtr MaterialManager::getMaterialByIdx(int idx)
{
	if (idx > (int)_materialDef->size()-1)
		return nullptr;

	return _materialDef->at(idx);
}


void MaterialManager::addMaterial(Material::SPtr material)
{
	_materialIdx[material->getID()] = (int)_materialDef->size();
	_materialDef->push_back(material);
}

void MaterialManager::setSlotNumber(int size)
{
	_slots->setSlotQtty(size);
}

int MaterialManager::getSlotNumber()
{
	return _slots->getSlotQtty();
}

void MaterialManager::setMaterialSize(int size)
{
	_materialSize = size;
	_materialDef->reserve(_materialSize);
}


int MaterialManager::getMaterialQtty()
{
	if (_materialDef->size() > _materialSize)
		_materialSize = (int)_materialDef->size();
	return _materialSize;
}