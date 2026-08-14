#include "Material.h"

Material::Material()
{
	_slots = make_shared<vector<TextureSlot::SPtr>>(PREDEFINED_MATERIAL_NUMBERS);
	_id = 0;
	_description = "";
}

void Material::setID(int id)
{
	_id = id;
}

int Material::getID()
{
	return _id;
}

void Material::setDescription(string desc)
{
	_description = desc;
}

string Material::getDescription()
{
	return _description;
}

void Material::addSlot(TEXTURE_TYPE type, TextureSlot::SPtr slot)
{
	_slots->at(type) = slot;
}

TextureSlot::SPtr Material::getSlot(TEXTURE_TYPE type)
{
	return _slots->at(type);
}

unsigned int Material::getSlotQtty()
{
	return (unsigned int)_slots->size();
}

TextureSlot::SVectorPtr Material::getSlots()
{
	return _slots;
}