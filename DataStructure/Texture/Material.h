#pragma once
#include <string>
#include "Mesh/mesh_enums.h"
#include "Texture/TextureSlot.h"
#include <vector>
using namespace std;

#ifndef PREDEFINED_MATERIAL_NUMBERS
#define PREDEFINED_MATERIAL_NUMBERS TEXTURE_TYPE::LAST
#endif 

/*
Material class to store:
- all the texturesIdx of the material
- description
- id
*/
class Material
{
private:
	int _id;
	string _description;
	TextureSlot::SVectorPtr _slots;

public:
	typedef shared_ptr<Material> SPtr;
	typedef shared_ptr<vector<shared_ptr<Material>>> SVectorPtr;

	Material();

	//set the material ID
	void setID(int id);
	
	//return the material ID
	int getID();
	
	//set the description for the material
	void setDescription(string desc);

	//return the description of the material
	string getDescription();

	//adds a slot of texture
	void addSlot(TEXTURE_TYPE type, TextureSlot::SPtr slot);

	//return the slot of TEXTURE_TYPE type
	TextureSlot::SPtr getSlot(TEXTURE_TYPE type);

	//return the amount of slots
	unsigned int getSlotQtty();

	//return a vector of all the slots..
	TextureSlot::SVectorPtr getSlots();
};

