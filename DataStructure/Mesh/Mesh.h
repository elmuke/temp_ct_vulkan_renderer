#pragma once
#include <vector>
#include <memory>
#include "Vertex3D.h"
#include "Normal.h"
#include "TextureVertex.h"
#include "MeshTriangle.h"
#include "mesh_enums.h"

using namespace std;

class Mesh
{

private:
	unsigned int _id, _meshVertexQtty, _normalQtty, _textureVertexQtty, _tensionValuesQtty;

	//number of indexes (amount of triangles in the mesh)
	unsigned int _meshTriangleIndexSize;
	
	//vertex coords
	shared_ptr<vector<Vertex3D::SPtr>> _meshVertexCoords;

	//normal coords
	shared_ptr < vector<Normal::SPtr>> _normalCoords;

	shared_ptr < vector<float>> _tensionValues = nullptr;

	//texture coords
	shared_ptr < vector<TextureVertex::SPtr>> _textureCoords;

	//mesh triangle indices
	shared_ptr < vector<MeshTriangle::SPtr>> _meshTriangleIndex;

	//normal triangle indices
	shared_ptr < vector<MeshTriangle::SPtr>> _normalTriangleIndex;

	//texture triangle indices
	shared_ptr < vector<MeshTriangle::SPtr>> _textureTriangleIndex;

	//mesh type
	MESH_TYPE _meshType;

public:
	typedef shared_ptr<Mesh> SPtr;

	Mesh();

	Mesh(unsigned int vertexSize);

	Mesh(unsigned int vertexSize, unsigned int normalSize, unsigned int textureVertexSize, unsigned int triangleIndexSize);
	Mesh(unsigned int vertexSize, unsigned int normalSize, unsigned int textureVertexSize, unsigned int triangleIndexSize, MESH_TYPE meshType);

	//set the amount of tension values
	void setTensionValuesQtty(int amount, bool reserveMemory = false);

	//return amount of tension values
	int getTensionValuesQtty();

	//add a tension value
	void addTensionValue(float tension);

	//set the tension values
	void setTensionValues(shared_ptr < vector<float>> tensionValues);
	
	//return the tension value with index idx
	float getTensionValue(int idx);
	
	//return all tension values
	shared_ptr < vector<float>> getTensionValues();

	//set the id of the mesh
	void setId(unsigned int id);

	//return the id of the mesh
	unsigned int getId();

	//set the mesh type:
	//INDEXED_MESH: default SMGT file form, where normal indexes and texture indexes are possibly differents
	//EXTENDED_NO_INDEXED: No need for indexes, all texturesIdx and normals index will be the same as triangle indexes
	void setMeshType(MESH_TYPE);

	//get the mesh type
	//INDEXED_MESH: default SMGT file form, where normal indexes and texture indexes are possibly differents
	//EXTENDED_NO_INDEXED: No need for indexes, all texturesIdx and normals index will be the same as triangle indexes
	MESH_TYPE getMeshType();
	
	//set the amount of normals of the mesh
	void setMeshVertexQtty(unsigned int size, bool reserve = true);

	//return the amount of vertex of the mesh
	unsigned int getMeshVertexQtty();
	
	//set the amount of normals
	void setNormalQtty(unsigned int size, bool reserve = true);
	
	//return the amount of normals
	unsigned int getNormalQtty();
	
	void setTextureVertexQtty(unsigned int size, bool reserve = true);

	//return the texture vertex quantity
	unsigned int getTextureVertexQtty();

	//return the number of the triangles of the mesh (qtty indexes / 3)
	unsigned int getMeshTriangleQtty();

	//return the number of indexes of the mesh (qtty of triangles * 3)
	unsigned int getMeshTriangleIdxQtty();

	void setMeshTriangleQtty(unsigned int meshTriangleCount, bool reserveMemory = true);

	//get the vertex of the mesh in position "index"
	Vertex3D::SPtr getVertex(int index);

	//get the normal in position "index"
	Normal::SPtr getNormal(int index);

	//get the texture vertex in position "index"
	TextureVertex::SPtr getTextureVertex(int index);

	//get mesh's indices of the triangle in position "index"
	MeshTriangle::SPtr getMeshTriangle(int index);

	//get normal triangle indices in position "index"
	MeshTriangle::SPtr getNormalTriangle(int index);

	//get texture indices in position "index"
	MeshTriangle::SPtr getTextureTriangle(int index);

	//get all the coordinates of the mesh
	Vertex3D::SVectorPtr getMeshCoords();

	//get all the coordinates of the normals
	Normal::SVectorPtr getNormalsCoords();

	//get all the coordinates of the texture
	TextureVertex::SVectorPtr getTextureCoords();

	//get mesh's triangles indices
	MeshTriangle::SVectorPtr getMeshTriangleIndexes();

	//get normal's triangles indices
	MeshTriangle::SVectorPtr getNormalTriangleIndexes();

	//get texture's triangles indices
	MeshTriangle::SVectorPtr getTextureTriangleIndexes();
	
	//set all the coordinates of the mesh
	void setMeshCoords(Vertex3D::SVectorPtr coords);

	//set all the coordinates of the normals
	void setNormals(Normal::SVectorPtr vectors);

	//set all the coordinates of the texture
	void setTextureCoords(TextureVertex::SVectorPtr coords);

	//set mesh's triangles indices
	void setMeshTriangleIndexes(MeshTriangle::SVectorPtr Indexes);

	//set normal's triangles indices
	void setNormalTriangleIndexes(MeshTriangle::SVectorPtr Indexes);

	//set texture's triangles indices
	void setTextureTriangleIndexes(MeshTriangle::SVectorPtr Indexes);
};

