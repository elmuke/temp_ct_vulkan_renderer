#include "MeshTriangle.h"

MeshTriangle::MeshTriangle() 
{
	idx1 = 0;
	idx2 = 0;
	idx3 = 0;
}

MeshTriangle::MeshTriangle(unsigned int index1, unsigned int index2, unsigned int index3) :
	idx1(index1), idx2(index2), idx3(index3)
{

}
