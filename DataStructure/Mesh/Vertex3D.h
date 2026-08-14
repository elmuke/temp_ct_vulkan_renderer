#pragma once
#include <memory>
#include <vector>

/*
class to define a Vertex(x,y,z)
*/
class Vertex3D
{
public:
	typedef std::shared_ptr<Vertex3D> SPtr;
	typedef std::shared_ptr<std::vector<Vertex3D::SPtr>> SVectorPtr;

	float x, y, z;

	Vertex3D();

	Vertex3D(float x, float y, float z);
};

