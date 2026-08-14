#pragma once
#include <memory>
using namespace std;

class StrConverter
{
public:
	//convert char[4] to unsigned int
	static unsigned int getUnsignedInt(char* str);

	//convert char[4] to int
	static int getInt(char* str);

	//convert char[1] to int
	static char getChar(char* str);

	//convert char[4] to float
	static float getFloat(char* str);

	//convert char[4] to float
	static float getFloat(const char* str);
};

