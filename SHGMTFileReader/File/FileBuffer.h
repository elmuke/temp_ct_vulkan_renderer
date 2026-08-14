#pragma once
#include <memory>
#include <string>
#include <Utils/StrConverter.h>
using namespace std;

class FileBuffer
{
private:
	//current index of the buffer to read from..
	unsigned int _index = 0;

	//buffer to store readed from file elements
	char* _buffer = nullptr;

public:
	//reserve memory for size chars in _buffer
    FileBuffer(int size);

	//return the pointer to the buffer
	char* getBufferToStore();

	/*
	* convert 4 bytes into unsigned int
	* reads from _buffer[_index] and updates _index variable to keep updated position
	*/
	unsigned int readUnsignedInt();

	/*
	* convert 4 bytes into float
	* reads from _buffer[_index] and updates _index variable to keep updated position
	*/
	float readFloat();

	/*
	* convert 1 bytes into char
	* reads from _buffer[_index] and updates _index variable to keep updated position
	*/
	char readChar();

	unsigned char readUnsignedChar();

	string readString(int size);

	~FileBuffer();
};

