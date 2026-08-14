#pragma once
#include <vector>
#include <memory>
#include "Mesh.h"
#include "MeshElement.h"

class MultiElementMesh
{


private:
	Mesh::SPtr _mesh;

	size_t _elementsQtty;

	MeshElement::SVectorPtr _elements;

public:
	typedef std::shared_ptr<MultiElementMesh> SPtr;
	typedef std::shared_ptr<std::vector<MultiElementMesh::SPtr>> SVectorPtr;

	MultiElementMesh(bool toCreateMesh=true);

	MultiElementMesh(unsigned int elementsCount, bool createMesh = true);
	
	void setMesh(std::shared_ptr<Mesh> mesh);

	void createMesh();

	void createElements(unsigned int memoryToReserve);

	void setElementQtty(unsigned int elementsQtty);

	size_t getElementQtty();

	std::shared_ptr<MeshElement> getElement(int idx);

	std::shared_ptr<std::vector<std::shared_ptr<MeshElement>>> getElements();

	std::shared_ptr<Mesh> getMesh();

	void addElement(std::shared_ptr<MeshElement> element);

	void setElements(std::shared_ptr<std::vector<std::shared_ptr<MeshElement>>> elements);
};

