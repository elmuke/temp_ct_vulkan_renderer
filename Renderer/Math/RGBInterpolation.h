#pragma once
#include <glm/glm.hpp>
using namespace std;
namespace scraphat::render::vulkan
{

		class RGBInterpolation
		{
			static float remap(float rangeMin, float rangeMax, float value);

		public:
			static glm::vec3 interpolateColor(float rangeMin, float rangeMax, float value, glm::vec3 color1, glm::vec3 color2);

		};



}