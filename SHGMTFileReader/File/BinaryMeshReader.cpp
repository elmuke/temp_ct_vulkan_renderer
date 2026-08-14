#include "BinaryMeshReader.h"

BinaryMeshReader::BinaryMeshReader(shared_ptr<ifstream> file) :
	SectionReader(file,make_shared<MultiElementMesh>())
{

	headerRead = false;
	_sectionSize = 0;
	_elementsNumber = 0;
	_totalElementsVertex = 0;
	_normalsQtty = 0; 
	_textureVQtty = 0;
	_triangleIdxQtty = 0;
}


void BinaryMeshReader::fill()
{
	readSectionSize();

	//reference to mesh
	auto mesh = _objectT->getMesh();

	//instantiating the buffered reader
	_buffer = make_unique<FileBuffer>(_sectionSize);
	char* buffer = _buffer->getBufferToStore();

	//read the full section..
	_file->read(buffer, sizeof(char) * _sectionSize);

	//reading the id
	mesh->setId(_buffer->readUnsignedInt());

	//reading the amount of elements
	_elementsNumber = _buffer->readUnsignedInt();
	_objectT->createElements(_elementsNumber);

	for (unsigned int i = 0; i < _elementsNumber; i++)
	{
		//reading the elements vertex
		unsigned int amountVert;
		amountVert = _buffer->readUnsignedInt();

		//adding a mesh element
		_objectT->getElements()->push_back(make_shared<MeshElement>(_totalElementsVertex, amountVert));

		_totalElementsVertex += amountVert;
	}

	mesh->setMeshVertexQtty(_totalElementsVertex);

	_normalsQtty = _buffer->readUnsignedInt();
	_textureVQtty = _buffer->readUnsignedInt();
	_triangleIdxQtty = _buffer->readUnsignedInt();

	mesh->setNormalQtty(_normalsQtty);
	mesh->setTextureVertexQtty(_textureVQtty);

	//I will read 3 numbers for each triangle..
	mesh->setMeshTriangleQtty(_triangleIdxQtty/3);

	readMeshesVertices();
	readNormalsVectors();
	readTextureVertices();
	readMeshTriangleIndices();
	readNormalTriangleIndices();
	readTextureIndices();
}


void BinaryMeshReader::readMeshesVertices()
{
	auto mesh = _objectT->getMesh();
	auto meshCoords = mesh->getMeshCoords();

	unsigned int meshVertexSize = mesh->getMeshVertexQtty();
	for (unsigned int j = 0; j < meshVertexSize; j++)
	{
		float x = _buffer->readFloat();
		float y = _buffer->readFloat();
		float z = _buffer->readFloat();

		meshCoords->push_back(make_shared<Vertex3D>(x, y, z));
	}
}

void BinaryMeshReader::readNormalsVectors()
{
	//create structure to store normal vector
	shared_ptr<vector<shared_ptr<Normal>>> normalsVector = make_shared<vector<shared_ptr<Normal>>>();
	normalsVector->reserve(_normalsQtty);

	for (unsigned int i = 0; i < _normalsQtty; i++)
	{
		float x = _buffer->readFloat();
		float y = _buffer->readFloat();
		float z = _buffer->readFloat();

		normalsVector->push_back(make_shared<Normal>(x, y, z));
	}
	_objectT->getMesh()->setNormals(normalsVector);
}

void BinaryMeshReader::readTextureVertices()
{
	//create structure to store texture verices
	shared_ptr<vector<shared_ptr<TextureVertex>>> textureVertices = make_shared<vector<shared_ptr<TextureVertex>>>();
	textureVertices->reserve(_textureVQtty);

	for (unsigned int i = 0; i < _textureVQtty; i++)
	{
		float u = _buffer->readFloat();
		float v = _buffer->readFloat();

		textureVertices->push_back(make_shared < TextureVertex>(u, v));
	}

	_objectT->getMesh()->setTextureCoords(textureVertices);
}

void BinaryMeshReader::readMeshTriangleIndices()
{
	//create structure to store mesh triangle indexes
	shared_ptr<vector<shared_ptr<MeshTriangle>>> indices = make_shared<vector<shared_ptr<MeshTriangle>>>();
	indices->reserve(_triangleIdxQtty / 3);
	unsigned int triangles = _triangleIdxQtty / 3;

	for (unsigned int i = 0; i < triangles; i++)
	{
		unsigned int ind1 = _buffer->readUnsignedInt();
		unsigned int ind2 = _buffer->readUnsignedInt();
		unsigned int ind3 = _buffer->readUnsignedInt();

		indices->push_back(make_shared < MeshTriangle>(ind1, ind2, ind3));
	}
	_objectT->getMesh()->setMeshTriangleIndexes(indices);
}

void BinaryMeshReader::readNormalTriangleIndices()
{
	
	//create structure to store mesh triangle indexes
	shared_ptr<vector<shared_ptr<MeshTriangle>>> indices = make_shared<vector<shared_ptr<MeshTriangle>>>();
	if (_normalsQtty > 0)
	{
		indices->reserve(_triangleIdxQtty / 3);

		for (unsigned int i = 0; i < _triangleIdxQtty / 3; i++)
		{
			unsigned int ind1 = _buffer->readUnsignedInt();
			unsigned int ind2 = _buffer->readUnsignedInt();
			unsigned int ind3 = _buffer->readUnsignedInt(); 

			indices->push_back(make_shared <MeshTriangle>(ind1, ind2, ind3));
		}
	}
	_objectT->getMesh()->setNormalTriangleIndexes(indices);
}

void BinaryMeshReader::readTextureIndices()
{
	//create structure to store mesh triangle indexes
	shared_ptr<vector<shared_ptr<MeshTriangle>>> indices = make_shared<vector<shared_ptr<MeshTriangle>>>();
	indices->reserve(_triangleIdxQtty / 3);

	for (unsigned int i = 0; i < _triangleIdxQtty / 3; i++)
	{
		unsigned int ind1 = _buffer->readUnsignedInt();
		unsigned int ind2 = _buffer->readUnsignedInt();
		unsigned int ind3 = _buffer->readUnsignedInt();

		indices->push_back(make_shared < MeshTriangle>(ind1, ind2, ind3));
	}

	_objectT->getMesh()->setTextureTriangleIndexes(indices);
}


shared_ptr<MultiElementMesh> BinaryMeshReader::getDS()
{
	return _objectT;
}