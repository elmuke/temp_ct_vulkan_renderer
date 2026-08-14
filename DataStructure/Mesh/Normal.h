#pragma once
#include <memory>
#include <vector>
using namespace std;

/*
class to store the normal components(x,y,z)
*/
class Normal
{
public:
	typedef shared_ptr<Normal> SPtr;
	typedef shared_ptr<vector<Normal::SPtr>> SVectorPtr;

	float x, y, z;

	Normal();

	Normal(float x, float y, float z);
};

