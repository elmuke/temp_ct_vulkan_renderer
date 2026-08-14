#include "MeshElement.h"

MeshElement::MeshElement() 
{
	_amount = 0;
	_end = 0;
	_start = 0;
}

MeshElement::MeshElement(unsigned int start, unsigned int amount)
{
	_start = start;
	_end = start + amount - 1;
	_amount = amount;

}

void MeshElement::setStartIdx(unsigned int start)
{
	_start = start;
	if (_amount != 0)
		_end = _start + _amount - 1;
}

unsigned int MeshElement::getStartIdx()
{
	return _start;
}

void MeshElement::setEndIdx(unsigned int end)
{
	_end = end;
	_amount = _end - _start + 1;
}

unsigned int MeshElement::getEndIdx()
{
	return _end;
}

void MeshElement::setAmount(unsigned int amount)
{
	_amount = amount;
	_end = _start + _amount - 1;
}

unsigned int MeshElement::getAmount()
{
	return _amount;
}

TextureHolder::SPtr MeshElement::getTextures(TEXTURE_TYPE desc)
{
	return _textures[desc];
}

bool MeshElement::existTexture(TEXTURE_TYPE desc)
{
	return (_textures.find(desc) != _textures.end());
}

void MeshElement::setTextures(TEXTURE_TYPE desc, TextureHolder::SPtr textures)
{
	_textures[desc] = textures;
}

void MeshElement::addTexture(TEXTURE_TYPE desc, TextureSlot::SPtr texture)
{
	if (_textures[desc] == nullptr)
		_textures[desc] = make_shared<TextureHolder>();

	_textures[desc]->addTexture(texture);
}

TextureSlot::SPtr MeshElement::getTexture(TEXTURE_TYPE desc, int pos)
{
	if (_textures[desc] == nullptr)
		return nullptr;

	return _textures[desc]->getTexture(pos);
}

void MeshElement::setTextureId(unsigned int textureId)
{
	_textureId = textureId;
}

unsigned int MeshElement::getTextureId()
{
	return _textureId;
}