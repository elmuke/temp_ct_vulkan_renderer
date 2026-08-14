#pragma once

#ifndef DEFAULT_ROUGHNESS_VALUE
#define DEFAULT_ROUGHNESS_VALUE 0.00
#endif

enum TEXTURE_TYPE
{
	TEXTURE_ALBEDO,
	TEXTURE_NORMAL_MAP,
	TEXTURE_METALNESS,
	TEXTURE_ROUGHNESS,
	TEXTURE_MIXING,
	TEXTURE_SOLID,
	TEXTURE_AO,
	TEXTURE_SHADOW_MAP,
	LAST
};


enum class MESH_TYPE
{
	//default SMGT file form, where normal indexes and texture indexes are differents
	INDEXED_MESH,

	//No need for indexes, all texturesIdx and normals index will be the same as triangle indexes
	EXTENDED_NO_INDEXED
};

enum class TEXTURE_CONFIG
{
	TYPE_FILE_PATH, TYPE_COLOR
};


enum class TEXTURE_FORMAT
{
	TEXTURE_RGB, TEXTURE_SRGB
};
