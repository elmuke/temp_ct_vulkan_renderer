#pragma once
#include "SectionReader.h"
#include "Mesh/Mesh.h"
#include "Mesh/MultiElementMesh.h"

using namespace std;

/*
* Read a MultiMesh object as shared_ptr and stores the 
* readed into it..
*/
class BinaryMeshReader: public SectionReader<MultiElementMesh>
{
protected:
	bool headerRead;

	unsigned int _elementsNumber;

	unsigned int _totalElementsVertex;

	unsigned int _normalsQtty, _textureVQtty, _triangleIdxQtty;

	// read all meshes vertices
	void readMeshesVertices();

	// read all normal vectors
	void readNormalsVectors();

	void readTextureVertices();

	void readMeshTriangleIndices();

	void readNormalTriangleIndices();

	void readTextureIndices();

public:
	BinaryMeshReader(shared_ptr<ifstream> file);
	
	void fill();
	
	shared_ptr<MultiElementMesh> getDS();
};

