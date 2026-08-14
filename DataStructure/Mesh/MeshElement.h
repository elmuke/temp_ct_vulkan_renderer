#pragma once
#include <memory>
#include <vector>
#include "Texture/TextureSlot.h"
#include "Texture/TextureHolder.h"
#include "mesh_enums.h"
#include <unordered_map>

using namespace std;
/*
* USED APPROACH:
* to have the Start and End index defining an element
* on the vertex list..
*
* ANOTHER APPROACH:
* to have Start and End position in memory then there 
* is no need to know the list indexes, only the amount 
* and size of elements.(more complex)
*/
class MeshElement
{
public: 
	typedef pair<TEXTURE_TYPE, TextureHolder::SPtr> TEXT_PAIR_TYPE;
	typedef shared_ptr<MeshElement> SPtr;
	typedef shared_ptr<vector<MeshElement::SPtr>> SVectorPtr;

private:
	//start idx from the list of vertices to define the element
	unsigned int _start;

	//end idx of the list of vertices to define the element
	unsigned int _end;

	//amount vertices
	unsigned int _amount;

	unordered_map<TEXTURE_TYPE, TextureHolder::SPtr> _textures;

	unsigned int _textureId;


public:
	MeshElement();

	MeshElement(unsigned int start, unsigned int amount);

	//set the texture material id
	void setTextureId(unsigned int textureId);

	//return the texture material id
	unsigned int getTextureId();

	//set start index of the element
	void setStartIdx(unsigned int start);

	//get start index of the element
	unsigned int getStartIdx();
	
	//set end index of the element
	void setEndIdx(unsigned int end);

	//get end index of the element
	unsigned int getEndIdx();

	//set the amount of indices
	void setAmount(unsigned int amount);

	//return the amount of indices..
	unsigned int getAmount();

	//return the texturesIdx for TEXTURE_TYPE desc
	TextureHolder::SPtr getTextures(TEXTURE_TYPE desc);

	bool existTexture(TEXTURE_TYPE desc);

	//set the texturesIdx for TEXTURE_TYPE desc
	void setTextures(TEXTURE_TYPE desc, TextureHolder::SPtr textures);

	//add a texture for  TEXTURE_TYPE desc
	void addTexture(TEXTURE_TYPE desc, TextureSlot::SPtr texture);

	//return the texture TEXTURE_TYPE in position 'pos'
	TextureSlot::SPtr getTexture(TEXTURE_TYPE desc, int pos);
	   
};

