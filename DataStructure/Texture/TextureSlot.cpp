#include "TextureSlot.h"

TextureSlot::TextureSlot()
{

}

TextureSlot::TextureSlot(float r, float g, float b, float a, bool refactor)
{
	if (refactor)
	{
		r = r / (float)255;
		g = g / (float)255;
		b = b / (float)255;
		a = a / (float)255;
	}
	setColor(r, g, b, a);
}

TextureSlot::TextureSlot(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
	float red = (float)r / (float)255;
	float green = (float)g / (float)255;
	float blue = (float)b / (float)255;
	float alpha = (float)a / (float)255;
	setColor(red, green, blue, alpha);
}

TextureSlot::TextureSlot(Color color)
{
	setTextureType(TEXTURE_CONFIG::TYPE_COLOR);
	setColor(color);
}

TextureSlot::TextureSlot(string path)
{
	setTextureType(TEXTURE_CONFIG::TYPE_FILE_PATH);
	setPath(path);
}

TEXTURE_CONFIG TextureSlot::getTextureType()
{
	return _type;
}

TEXTURE_FORMAT TextureSlot::getTextureFormat()
{
	return _format;
}

void TextureSlot::setTextureFormat(TEXTURE_FORMAT format)
{
	_format = format;
}

void TextureSlot::setTextureType(TEXTURE_CONFIG type)
{
	_type = type;
}


void TextureSlot::setColor(float r, float g, float b, float a, bool refactor)
{
	if (refactor)
	{
		r = r / (float)255;
		g = g / (float)255;
		b = b / (float)255;
		a = a / (float)255;
	}
	setColor(Color({ r, g, b, a }));
}

void TextureSlot::setColor(Color color, bool refactor)
{
	if (refactor)
		_color = Color(color.r / (float)255, color.g / (float)255, color.b / (float)255, color.a / (float)255);
	else
		_color = color;

	_path.clear();
	setTextureType(TEXTURE_CONFIG::TYPE_COLOR);
}

TextureSlot::Color TextureSlot::getColor()
{
	return _color;
}

void TextureSlot::setPath(string path)
{
	_path = path;
	setTextureType(TEXTURE_CONFIG::TYPE_FILE_PATH);
}

string TextureSlot::getPath()
{
	return _path;
}