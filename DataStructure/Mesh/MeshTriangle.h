#pragma once
#include <memory>
#include <vector>
using namespace std;
/*
Triangle of the Mesh defined by 3 indices(idx1, idx2, idx3)
*/
class MeshTriangle
{
public:
	typedef shared_ptr<MeshTriangle> SPtr;
	typedef shared_ptr<vector<MeshTriangle::SPtr>> SVectorPtr;

	unsigned int idx1, idx2, idx3;

	MeshTriangle();

	MeshTriangle(unsigned int index1, unsigned int index2, unsigned int index3);
};

