#include "FileBuffer.h"
#include <iostream>
#include <cstdint>
#include <cstring>

FileBuffer::FileBuffer(int size)
{
	_buffer = new char[size];
	_index = 0;
}

char* FileBuffer::getBufferToStore()
{
	return _buffer;
}

char FileBuffer::readChar()
{
	return _buffer[_index++];
}

unsigned char FileBuffer::readUnsignedChar()
{
	return (unsigned char)_buffer[_index++];
}

string FileBuffer::readString(int size)
{
	string toReturn;
	toReturn.reserve(size);

	for (int i = 0; i < size; i++)
		toReturn.push_back(_buffer[_index++]);

	return toReturn;
}

unsigned int FileBuffer::readUnsignedInt()
{
	unsigned int num = StrConverter::getUnsignedInt(&_buffer[_index]);;
	/*for (int i = 0; i < 4; ++i)
	{
		num += _buffer[_index + i] << (i * 8);    // += could have also been used
	}*/
	_index += 4;
	return num;
}

float FileBuffer::readFloat()
{
	float f;
	std::memcpy(&f, &_buffer[_index], sizeof(f));
	_index += 4;
	return f;
}


FileBuffer::~FileBuffer()
{
	delete _buffer;
}
