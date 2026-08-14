#pragma once
#include <memory>
#include <fstream>
#include "Utils/StrConverter.h"
#include "File/BinaryMeshReader.h"
#include "Data/Data.h"
#include "TextureSectionReader.h"

using namespace std;
#ifndef SECTION_TYPE_MESH
#define SECTION_TYPE_MESH 1
#endif // !SECTION_TYPE_MESH

class FileReader
{
private:
	char _fileVersion;
	char _amountSections;
	char _sectionType;
	char _meshType;
	unsigned int _fileSize;
	char _header[6];
	shared_ptr<ifstream> _file;
	string _filename;
	shared_ptr<MultiElementMesh> _mesh;

	shared_ptr<Data> _data;
	
public:
	FileReader(string filename);

	void readSections();

	void readHeader();

	void readAll();

	void setData(shared_ptr<Data> data);

	shared_ptr<Data> getData();
};

