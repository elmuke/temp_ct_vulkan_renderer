#include "Mesh.h"

Mesh::Mesh()
{
	_meshVertexCoords = make_shared<vector<shared_ptr<Vertex3D>>>();

	_normalCoords = make_shared<vector<shared_ptr<Normal>>>();

	_tensionValues = make_shared<vector<float>>();

	_textureCoords = make_shared<vector<shared_ptr<TextureVertex>>>();

	_meshTriangleIndex = make_shared< vector<shared_ptr<MeshTriangle>>>();

	 _normalTriangleIndex = make_shared<vector<shared_ptr<MeshTriangle>>>();

	 _textureTriangleIndex = make_shared<vector<shared_ptr<MeshTriangle>>>();

	 _meshType = MESH_TYPE::INDEXED_MESH;

	 _id = 0;
	 _meshVertexQtty = 0;
	 _normalQtty = 0;
	 _textureVertexQtty = 0;
	 _meshTriangleIndexSize = 0;
	 _tensionValuesQtty = 0;
}

Mesh::Mesh(unsigned int vertexSize):
	Mesh()
{
	setMeshVertexQtty(vertexSize);
}

Mesh::Mesh(unsigned int vertexSize, unsigned int normalSize, unsigned int textureVertexSize, unsigned int triangleIndexSize):
	Mesh()
{
	setMeshVertexQtty(vertexSize);
	setNormalQtty(normalSize);
	setTextureVertexQtty(textureVertexSize);
	setMeshTriangleQtty(triangleIndexSize);
}

Mesh::Mesh(unsigned int vertexSize, unsigned int normalSize, unsigned int textureVertexSize, unsigned int triangleIndexSize, MESH_TYPE meshType) :
	Mesh()
{
	_meshType = meshType;
	setMeshVertexQtty(vertexSize);
	setNormalQtty(normalSize);
	setTextureVertexQtty(textureVertexSize);
	setMeshTriangleQtty(triangleIndexSize);
}

void Mesh::setId(unsigned int id)
{
	_id = id;
}

unsigned int Mesh::getId()
{
	return _id;
}

void Mesh::setTensionValues(shared_ptr < vector<float>> tensionValues)
{
	_tensionValues = tensionValues;
}

void Mesh::setTensionValuesQtty(int amount, bool reserveMemory)
{
	_tensionValues = make_shared<vector<float>>();
	if (reserveMemory)
		_tensionValues->reserve(amount);
	_tensionValuesQtty = amount;
}

int Mesh::getTensionValuesQtty()
{
	return _tensionValuesQtty > _tensionValues->size()? _tensionValuesQtty : (int)_tensionValues->size();
}

void Mesh::addTensionValue(float tension)
{
	_tensionValues->push_back(tension);
}

float Mesh::getTensionValue(int idx)
{
	return _tensionValues->at(idx);
}

shared_ptr < vector<float>> Mesh::getTensionValues()
{
	return _tensionValues;
}


void Mesh::setMeshType(MESH_TYPE meshType)
{
	_meshType = meshType;
	if (_meshType == MESH_TYPE::INDEXED_MESH)
	{
		if (_normalTriangleIndex->capacity() != _meshTriangleIndexSize)
		{
			_normalTriangleIndex->reserve(_meshTriangleIndexSize);
			_textureTriangleIndex->reserve(_meshTriangleIndexSize);
		}
	}
	else
	{
		_normalTriangleIndex->clear();
		_textureTriangleIndex->clear();
	}
}

MESH_TYPE Mesh::getMeshType()
{
	return _meshType;
}

void Mesh::setMeshVertexQtty(unsigned int qtty, bool reserveMemory)
{
	_meshVertexQtty = qtty;
	if (reserveMemory)
		_meshVertexCoords->reserve(qtty);

	_meshVertexQtty = qtty;
	_meshVertexCoords->reserve(qtty);
}

unsigned int Mesh::getMeshVertexQtty()
{
	if (_meshVertexCoords->size() > _meshVertexQtty)
		_meshVertexQtty = (unsigned int)_meshVertexCoords->size();

	return _meshVertexQtty;

}

void Mesh::setNormalQtty(unsigned int qtty, bool reserveMemory)
{
	_normalQtty = qtty;
	if (reserveMemory)
		_normalCoords->reserve(qtty);
}

unsigned int Mesh::getNormalQtty()
{
	if (_normalCoords->size() > _normalQtty)
		_normalQtty = (unsigned int)_normalCoords->size();

	return _normalQtty;
}

void Mesh::setTextureVertexQtty(unsigned int qtty, bool reserveMemory)
{
	_textureVertexQtty = qtty;
	if (reserveMemory)
		_textureCoords->reserve(qtty);
}

unsigned int Mesh::getTextureVertexQtty()
{
	if (_textureCoords->size() > _textureVertexQtty)
		_textureVertexQtty = (unsigned int)_textureCoords->size();

	return _textureVertexQtty;
}

unsigned int Mesh::getMeshTriangleQtty()
{
/*	if (_meshTriangleIndex->size() > _meshTriangleIndexSize)
		_meshTriangleIndexSize = _meshTriangleIndex->size();*/
	return _meshTriangleIndexSize;
}

//get the number of triangles of the mesh
unsigned int Mesh::getMeshTriangleIdxQtty()
{
/*	if (_meshTriangleIndex->size() > _meshTriangleIndexSize)
		_meshTriangleIndexSize = _meshTriangleIndex->size();*/
	return _meshTriangleIndexSize;
}

void Mesh::setMeshTriangleQtty(unsigned int meshTriangleCount, bool reserveMemory)
{
	_meshTriangleIndexSize = meshTriangleCount;
	if (_meshTriangleIndex)
	{
		_meshTriangleIndex->reserve(meshTriangleCount);
		if (_meshType == MESH_TYPE::INDEXED_MESH)
		{
			_normalTriangleIndex->reserve(meshTriangleCount);
			_textureTriangleIndex->reserve(meshTriangleCount);
		}
	}
}

Vertex3D::SPtr Mesh::getVertex(int index)
{
	return _meshVertexCoords->at(index);
}


Normal::SPtr Mesh::getNormal(int index)
{
	return _normalCoords->at(index);
}

TextureVertex::SPtr Mesh::getTextureVertex(int index)
{
	return _textureCoords->at(index);
}

MeshTriangle::SPtr Mesh::getMeshTriangle(int index)
{
	return _meshTriangleIndex->at(index);
}

MeshTriangle::SPtr Mesh::getNormalTriangle(int index)
{
	return _normalTriangleIndex->at(index);
}

MeshTriangle::SPtr Mesh::getTextureTriangle(int index)
{
	return _textureTriangleIndex->at(index);
}

Vertex3D::SVectorPtr Mesh::getMeshCoords()
{
	return _meshVertexCoords;
}

Normal::SVectorPtr Mesh::getNormalsCoords()
{
	return _normalCoords;
}

TextureVertex::SVectorPtr Mesh::getTextureCoords()
{
	return _textureCoords;
}

MeshTriangle::SVectorPtr Mesh::getMeshTriangleIndexes()
{
	return _meshTriangleIndex;
}

MeshTriangle::SVectorPtr Mesh::getNormalTriangleIndexes()
{
	return _normalTriangleIndex;
}

MeshTriangle::SVectorPtr Mesh::getTextureTriangleIndexes()
{
	return _textureTriangleIndex;
}


void Mesh::setMeshCoords(Vertex3D::SVectorPtr coords)
{
	_meshVertexCoords = coords;
	_meshVertexQtty = (unsigned int)coords->size();
}

void Mesh::setNormals(Normal::SVectorPtr vectors)
{
	_normalCoords = vectors;
	_normalQtty = (unsigned int)vectors->size();
}


void Mesh::setTextureCoords(TextureVertex::SVectorPtr coords)
{
	_textureCoords = coords;
	_textureVertexQtty = (unsigned int)coords->size();
}

void Mesh::setMeshTriangleIndexes(MeshTriangle::SVectorPtr indexes)
{
	_meshTriangleIndex = indexes;
	_meshTriangleIndexSize = (unsigned int)indexes->size();
}

void Mesh::setNormalTriangleIndexes(MeshTriangle::SVectorPtr indexes)
{
	_normalTriangleIndex = indexes;
}

void Mesh::setTextureTriangleIndexes(MeshTriangle::SVectorPtr indexes)
{
	_textureTriangleIndex = indexes;
}