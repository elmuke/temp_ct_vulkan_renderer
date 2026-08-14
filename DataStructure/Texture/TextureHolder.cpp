#include "TextureHolder.h"

TextureHolder::TextureHolder()
{
	_textures = make_shared<vector<shared_ptr<TextureSlot>>>();
}

TextureHolder::TextureHolder(int reserve):
	TextureHolder()
{
	_textures->reserve(reserve);
}

void TextureHolder::addTexture(TextureSlot::SPtr texture)
{
	_textures->push_back(texture);
}

TextureSlot::SPtr TextureHolder::getTexture(int position)
{
	return _textures->at(position);
}

void TextureHolder::setTextures(TextureSlot::SVectorPtr texures)
{
	_textures = texures;
}

TextureSlot::SVectorPtr TextureHolder::getTextures()
{
	return _textures;
}

size_t TextureHolder::size()
{
	return _textures->size();
}