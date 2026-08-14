#pragma once

#include <fstream>
#include "FileBuffer.h"
#include <memory>
using namespace std;

/*
The main idea is to inherit from this class to instantiating it with structure(class) to store all data
and it will return the data filled
*/
//T -> structure to store all things to read..
template <class T>
class SectionReader
{
protected:
	shared_ptr<T> _objectT;
	shared_ptr<ifstream> _file;
	string _filename;

	unsigned int _sectionSize;

	//to parse from a buffer readed from file
	unique_ptr<FileBuffer> _buffer;

	void readSectionSize()
	{
		char header[6];

		//reading the section size
		_file->read(header, 4);
		_sectionSize = StrConverter::getUnsignedInt(header);
	}

public:
	SectionReader()
	{
		_objectT = nullptr;
		_file = nullptr;
	}

	SectionReader(shared_ptr<ifstream> file, shared_ptr<T> store)
	{
		_objectT = store;
		_file = file;
	}

	void setFile(shared_ptr<ifstream> file)
	{
		_file = file;
	}

	shared_ptr<T> getData()
	{
		return _objectT;
	}

	void setData(shared_ptr<T> objectToStore)
	{
		_objectT = objectToStore;
	}

	//to fill all data to _objectT structure...
	virtual void fill() = 0;

	//to skip the section 
	void skip()
	{
		readSectionSize();

		char* tempR = new char[_sectionSize + 1];
		_file->read(tempR, _sectionSize);
		delete[] tempR;
	}
};