#pragma once
#include "SectionReader.h"
#include "Mesh/Mesh.h"
#include "Mesh/MultiElementMesh.h"
#include "Data/Data.h"
using namespace std;

class TextureSectionReader : public SectionReader< Data>
{
	bool headerRead;

	unsigned int _meshId;

	unsigned int _elementsQtty;

public:
	TextureSectionReader(shared_ptr<ifstream> file, Data::SPtr data);

	void fill();

	Data::SPtr getDS();
};

