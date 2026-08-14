//
// Created by Enrique on 19/07/2021.
//

#ifndef VULKAN_RENDERER_TANGENTCALCULATOR_H
#define VULKAN_RENDERER_TANGENTCALCULATOR_H
#include <glm/glm.hpp>

namespace scraphat::render::vulkan
{
	class TangentCalculator
	{
	public:
        static void makeTangents(uint32_t nIndices, uint32_t* indices,
                                 const glm::vec3 *positions, const glm::vec3 *normals,
                                 const glm::vec2 *texCoords, glm::vec4 *tangents);

	};
}

#endif //VULKAN_RENDERER_TANGENTCALCULATOR_H
