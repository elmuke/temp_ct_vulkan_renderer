#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Mesh/mesh_enums.h"
using namespace std;

/*
class representing a texture slot
Texture slot could be:
- color (rgba)
or 
- texture path

Texture format could be:
- RGB
or 
- SRGB
*/
class TextureSlot
{
public:

	class Color
	{
	public:
		Color()
		{}

		Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
		{
			r = (float)red / (float)255;
			g = (float)green / (float)255;
			b = (float)blue / (float)255;
			a = (float)alpha / (float)255;
		}

		Color(float red, float green, float blue, float alpha)
		{
			r = red;
			g = green;
			b = blue;
			a = alpha;
		}
		float r=0, g=0, b=0, a=1;
	};

private:
	
	/*
	texture type: 
		TYPE_FILE_PATH -> when is a path to texture (_path will have a value and color will have no value)
		TYPE_COLOR -> when is a solid color (_color will have a value and _path will be empty)
	*/
	TEXTURE_CONFIG _type;
	Color _color;
	string _path;

	/*
	to set the texture type (RGB o SRGB)
	default is RGB
	*/
	TEXTURE_FORMAT _format = TEXTURE_FORMAT::TEXTURE_RGB;


public:
	typedef shared_ptr<TextureSlot> SPtr;
	typedef shared_ptr<vector<TextureSlot::SPtr>> SVectorPtr;

	TextureSlot();

	/*
	color: color with each channel between [0,1]
	*/
	TextureSlot(Color color);

	/*
	r,g,b,a -> color channel 
	if refactor is false then the colors will be saved as is (to correctly work, the colors need to be [0,1]
	if refactor is true, then the colors will be asumed are in [0,255] and will be rescaled to [0,1]
	*/
	TextureSlot(float r, float g, float b, float a=1, bool refactor=false);

	/*
	r, g, b, a->color channel [0,255]
	*/
	TextureSlot(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255);

	TextureSlot(string path);

	TEXTURE_CONFIG getTextureType();

	TEXTURE_FORMAT getTextureFormat();
	void setTextureFormat(TEXTURE_FORMAT format);

	void setTextureType(TEXTURE_CONFIG type);

	/*
	r,g,b,a -> color channel 
	if refactor is false then the colors will be saved as is (to correctly work, the colors need to be [0,1]
	if refactor is true, then the colors will be asumed are in [0,255] and will be rescaled to [0,1]
	*/
	void setColor(float r, float g, float b, float a, bool refactor=false);

	void setColor(Color color, bool refactor = false);

	Color getColor();

	void setPath(string path);

	string getPath();
};
