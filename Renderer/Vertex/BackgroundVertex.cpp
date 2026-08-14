//
// Created by Enrique on 08/05/2024.
//

#include "BackgroundVertex.h"

vk::VertexInputBindingDescription BackgroundVertex::getBindingDescription()
{
    vk::VertexInputBindingDescription bindingDescription = {};
    bindingDescription.binding = 0;
    bindingDescription.stride = sizeof(BackgroundVertex);
    bindingDescription.inputRate = vk::VertexInputRate::eVertex;

    return bindingDescription;
}

shared_ptr<std::vector<vk::VertexInputAttributeDescription>> BackgroundVertex::getAttributeDescription()
{
    shared_ptr<std::vector<vk::VertexInputAttributeDescription>> attributeDescriptions =
            make_shared<std::vector<vk::VertexInputAttributeDescription>>(2);

    //calling super class gettAttributeDesc and adding to this to return it
    //attributeDescriptions->at(0) = Vertex::getAttributeDescription()->at(0);
    attributeDescriptions->at(0).binding = 0;
    attributeDescriptions->at(0).location = 0;
    attributeDescriptions->at(0).format = vk::Format::eR32G32B32Sfloat;
    attributeDescriptions->at(0).offset = offsetof(BackgroundVertex, Pos);

    attributeDescriptions->at(1).binding = 0;
    attributeDescriptions->at(1).location = 1;
    attributeDescriptions->at(1).format = vk::Format::eR32G32Sfloat;
    attributeDescriptions->at(1).offset = offsetof(BackgroundVertex, Text);

    return attributeDescriptions;
}