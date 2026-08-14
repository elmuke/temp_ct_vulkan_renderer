#pragma once
#include "File/SectionReader.h"
#include "Mesh/MultiElementMesh.h"
#include "Texture/SlotManager.h"
#include "Texture/MaterialManager.h"
#include "Data/Data.h"

/*
class to read the texture information file
The file will have the format:

11 bytes: file version INFTEXTURES or INFTEXTURE2 
4 bytes -> the section size
slots:
	1 byte -> slot type:
		0 - empty slot
		1 - path to texture
			1-byte to know the size of the path
			n-bytes: path size
		2 - color texture
			4 bytes: rgba value of the color

Materials:
	1 byte: amount of materials
		1 byte: material Id
		1 byte: amount of texturesIdx
		for each texture:
			1 byte: number of the slot to indicate the texture/color


it will read and parse the file and will fill the Material using the MaterialManager class

if header of the file is "INFTEXTURES" then the albedo texturesIdx will be loaded by renderer as RGB images
if header of the file is "INFTEXTURE2" then the albedo texturesIdx will be loaded by renderer as SRGB images

the slots will be type:
0 -> null slot
1 -> path texture
2 -> solid color for all the texture

The texturesIdx will be in order (defined in "Mesh/mesh_enums.h"):
TEXTURE_ALBEDO, TEXTURE_NORMAL_MAP, TEXTURE_METALNESS, TEXTURE_ROUGHNESS, TEXTURE_MIXING, TEXTURE_SOLID, TEXTURE_AO, 

Will be a flag:
_fileVersion:
1 - first version of the file when all texturesIdx will be loaded as RGB
2 - second version when the texturesIdx or color in positions: TEXTURE_ALBEDO, TEXTURE_MIXING, TEXTURE_SOLID will be loaded as SRGB

in Material definition will be a condition to set TEXTURE_RGB or TEXTURE_SRGB flag to positions: TEXTURE_ALBEDO, TEXTURE_MIXING, TEXTURE_SOLID 
when _fileVersion is version 2
*/
class InfTextureReader
{
	//pointer to the Material Manager (definition of materials)
	MaterialManager::SPtr _material;

	string _filename;
	string _path;

	//to know the version of the file to load the texturesIdx as RGB or SRGB..
	unsigned int _fileVersion;

	unsigned int _sectionSize, _slotNumbers;

	unsigned int _materialQtty;

	//index of the mesh to fill
	int _startIdxToFill;

	TextureSlot::SPtr readSlot();

	//will read header:
	//INFTEXTURES or INFTEXTURE2 indicating file version (11 bytes)
	void readHeader();

	/*will read each slot:
	4 bytes -> the section size
	1 byte -> slot type:
		0 - empty slot
		1 - path to texture
			1-byte to know the size of the path
			n-bytes: path size
		2 - color texture
			4 bytes: rgba value of the color
	*/
	void readSlots();

	/*
	1 byte: amount of materials
	1 byte: material Id
	1 byte: amount of texturesIdx
	for each texture:
		1 byte: number of the slot to indicate the texture/color
	*/
	void readMaterialDef();

	shared_ptr<ifstream> _file;

	//to parse from a buffer readed from file
	unique_ptr<FileBuffer> _buffer;

	void readSectionSize()
	{
		char header[6];

		//reading the section size
		_file->read(header, 4);
		_sectionSize = StrConverter::getUnsignedInt(header);
	}

	string getAbsolutePath(string relative);
	

public :
	InfTextureReader();

	void setFilename(string path, string filename);

	//to start to fill the elements from the meshIdx
	void setStartIdxToFill(int meshIdx);

	void fill();

	void skip();

	MaterialManager::SPtr getMaterialManager();

	void setMaterialManager(MaterialManager::SPtr matMan);

	int getFileVersion();
};

