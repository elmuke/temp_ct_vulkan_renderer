//
// Created by Enrique on 25/06/2021.
//

#include "InterpolatedColorVertex.h"

vk::VertexInputBindingDescription InterpolatedColorVertex::getBindingDescription()
{
	vk::VertexInputBindingDescription bindingDescription = {};
	bindingDescription.binding = 0;
	bindingDescription.stride = sizeof(InterpolatedColorVertex);
	bindingDescription.inputRate = vk::VertexInputRate::eVertex;


	return bindingDescription;
}

shared_ptr<std::vector<vk::VertexInputAttributeDescription>> InterpolatedColorVertex::getAttributeDescription()
{
	shared_ptr<std::vector<vk::VertexInputAttributeDescription>> attributeDescriptions =
			make_shared<std::vector<vk::VertexInputAttributeDescription>>(5);

	//calling super class gettAttributeDesc and adding to this to return it
	//attributeDescriptions->at(0) = Vertex::getAttributeDescription()->at(0);
    attributeDescriptions->at(0).binding = 0;
    attributeDescriptions->at(0).location = 0;
    attributeDescriptions->at(0).format = vk::Format::eR32G32B32Sfloat;
    attributeDescriptions->at(0).offset = offsetof(InterpolatedColorVertex, Pos);

	attributeDescriptions->at(1).binding = 0;
	attributeDescriptions->at(1).location = 1;
	attributeDescriptions->at(1).format = vk::Format::eR32G32B32Sfloat;
	attributeDescriptions->at(1).offset = offsetof(InterpolatedColorVertex, Norm);

	attributeDescriptions->at(2).binding = 0;
	attributeDescriptions->at(2).location = 2;
	attributeDescriptions->at(2).format = vk::Format::eR32G32Sfloat;
	attributeDescriptions->at(2).offset = offsetof(InterpolatedColorVertex, Text);

	attributeDescriptions->at(3).binding = 0;
	attributeDescriptions->at(3).location = 3;
	attributeDescriptions->at(3).format = vk::Format::eR32G32B32A32Sfloat;
	attributeDescriptions->at(3).offset = offsetof(InterpolatedColorVertex, Tangent);

    /*attributeDescriptions->at(4).binding = 0;
    attributeDescriptions->at(4).location = 4;
    attributeDescriptions->at(4).format = vk::Format::eR32G32B32A32Sfloat;
    attributeDescriptions->at(4).offset = offsetof(InterpolatedColorVertex, BiTangent);*/

	attributeDescriptions->at(4).binding = 0;
	attributeDescriptions->at(4).location = 4;
	attributeDescriptions->at(4).format = vk::Format::eR32G32B32A32Sfloat;
	attributeDescriptions->at(4).offset = offsetof(InterpolatedColorVertex, Color);

	return attributeDescriptions;
}