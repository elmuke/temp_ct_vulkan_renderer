#pragma once
#include <memory>
#include <vector>
using namespace std;
/*
class to store the texture vertex(u,v)
*/
class TextureVertex
{
public: 
	typedef shared_ptr<TextureVertex> SPtr;
	typedef shared_ptr<vector<TextureVertex::SPtr>> SVectorPtr;
	float u, v;

	TextureVertex();
	TextureVertex(float u, float v);
};

