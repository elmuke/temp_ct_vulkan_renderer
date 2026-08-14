#pragma once
#include "Texture/Material.h"
#include "Texture/TextureSlot.h"
#include "Texture/SlotManager.h"
#include <unordered_map>
#include <vector>
using namespace std;

/*
To manage the materials
*/
class MaterialManager
{
	//for the slots
	SlotManager::SPtr _slots;

	//to material definitions
	Material::SVectorPtr _materialDef;

	//for the index of the materials (id material, position in vector)
	unordered_map<int, int> _materialIdx;

	int _materialSize;
public:
	typedef shared_ptr<MaterialManager> SPtr;
	typedef shared_ptr<vector<shared_ptr<MaterialManager>>> SVectorPtr;

	MaterialManager();

	//return the slot manager
	SlotManager::SPtr getSlotManager();

	//return the material searching for ID
	Material::SPtr getMaterialById(int id);

	//return the material searching for Index
	Material::SPtr getMaterialByIdx(int idx);

	//adds a material
	void addMaterial(Material::SPtr materialDef);

	//set the slot number
	void setSlotNumber(int size);

	//set amount of materials
	void setMaterialSize(int size);

	int getSlotNumber();

	int getMaterialQtty();
};

