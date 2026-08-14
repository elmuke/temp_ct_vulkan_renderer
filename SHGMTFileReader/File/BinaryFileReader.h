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

class BinaryFileReader
{
protected:
	shared_ptr<T> _objectT;
	shared_ptr<ifstream> _file;
	string _filename;

	//to parse from a buffer readed from file
	unique_ptr<FileBuffer> _buffer;
	
public:
	BinaryFileReader(string filename, shared_ptr<T> store):
		_file(make_shared<ifstream>(filename, std::ios::binary | std::ios::in))
	{
		_objectT = store;
		_filename = filename;
	}

	//to fill all data to _toStore structure...
	virtual void fill() = 0;
};

