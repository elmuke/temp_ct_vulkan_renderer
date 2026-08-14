#include "StrConverter.h"

#include <cstring>

char StrConverter::getChar(char* str)
{
	return str[0];
}

int StrConverter::getInt(char* str)
{
	int num = 0;
	for (int i = 0; i < 4; ++i)
	{
		num += str[i] << (i * 8);    // += could have also been used
	}
	return num;
}

unsigned int StrConverter::getUnsignedInt(char* str)
{
	/*unsigned int num = 0;
	memcpy(&num, &str, sizeof(num));*/
	unsigned int num = 0;
	for (int i = 0; i < 4; ++i)
	{
		num += (unsigned char)str[i] << (i * 8);    // += could have also been used
	}
	return num;
}

float StrConverter::getFloat(char* str)
{
	float f;
	memcpy(&f, &str, sizeof(f));
	return f;
}

float StrConverter::getFloat(const char* str)
{
	float f;
	memcpy(&f, &str, sizeof(f));
	return f;
}
