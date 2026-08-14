#pragma once
#include <vector>
#include <memory>
#include "Texture/TextureSlot.h"
using namespace std;

/*
Class to store TextureSlot objects..
*/
class TextureHolder
{
public:
	//smart pointer of TextureHolder
	typedef shared_ptr<TextureHolder> SPtr;

	//array of TextureHolders...
	typedef shared_ptr<vector<TextureHolder::SPtr>> SVectorPtr;
	
private:
	//array of TextureHolders...
	TextureSlot::SVectorPtr _textures;

public: 
	TextureHolder();

	TextureHolder(int reserve);

	//add a TextureSlot
	void addTexture(TextureSlot::SPtr texture);

	//get Texture slot in "position"
	TextureSlot::SPtr getTexture(int position);

	//set the textureSlot array
	void setTextures(TextureSlot::SVectorPtr texures);

	TextureSlot::SVectorPtr getTextures();

	//get the size of the texturesIdx..
	size_t size();
};

