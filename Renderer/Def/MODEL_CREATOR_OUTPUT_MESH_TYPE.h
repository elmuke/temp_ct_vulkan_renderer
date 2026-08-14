//
// Created by Enrique on 7/7/2021.
//

#ifndef VULKAN_RENDERER_MODEL_CREATOR_OUTPUT_MESH_TYPE_H
#define VULKAN_RENDERER_MODEL_CREATOR_OUTPUT_MESH_TYPE_H
namespace scraphat::render::vulkan
{
    enum class MODEL_CREATOR_OUTPUT_MESH_TYPE
    {
        //MESH_BY_ELEMENT->create one mesh by each element.. (supposed to be slower)
        MESH_BY_ELEMENT,

        //SINGLE_MESH_WITHOUT_ELEMENTS->to create only a mesh by each element
        //(supposed to optimize by calling 1 Draw call by each mesh instead of each Draw call by element)
        SINGLE_MESH_WITHOUT_ELEMENTS
    };
}
#endif //VULKAN_RENDERER_MODEL_CREATOR_OUTPUT_MESH_TYPE_H
