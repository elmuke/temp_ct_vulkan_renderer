#include "MultiElementMesh.h"

MultiElementMesh::MultiElementMesh(bool toCreateMesh)
{
	_mesh = nullptr;
	_elements = nullptr;

	_elementsQtty = 0;
	if (toCreateMesh)
		createMesh();
}

MultiElementMesh::MultiElementMesh(unsigned int elementsCount, bool toCreateMesh)
{
	_elementsQtty = elementsCount;
	_elements = make_shared<vector<shared_ptr<MeshElement>>>();
	_elements->reserve(elementsCount);
	if (toCreateMesh)
		createMesh();
}

void MultiElementMesh::setMesh(shared_ptr<Mesh> mesh)
{
	_mesh = mesh;
}

void MultiElementMesh::createMesh()
{
	_mesh = make_shared<Mesh>();
}

void MultiElementMesh::createElements(unsigned int memoryToReserve)
{
	_elements = make_shared<vector<shared_ptr<MeshElement>>>();
	_elements->reserve(memoryToReserve);
	_elementsQtty = memoryToReserve;
}

void MultiElementMesh::setElementQtty(unsigned int elementsQtty)
{
	_elementsQtty = elementsQtty;
}

size_t MultiElementMesh::getElementQtty()
{
	return _elementsQtty;
}

shared_ptr<Mesh> MultiElementMesh::getMesh()
{
	return _mesh;
}

shared_ptr <MeshElement> MultiElementMesh::getElement(int idx)
{
	return _elements->at(idx);
}

shared_ptr<vector<shared_ptr<MeshElement>>> MultiElementMesh::getElements()
{
	return _elements;
}

void MultiElementMesh::addElement(shared_ptr<MeshElement> element)
{
	_elements->push_back(element);
}

void MultiElementMesh::setElements(shared_ptr<vector<shared_ptr<MeshElement>>> elements)
{
	_elements = elements;
}