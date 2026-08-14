#include "RGBInterpolation.h"

namespace scraphat::render::vulkan
{

		float RGBInterpolation::remap(float rangeMin, float rangeMax, float value)
		{
			if (rangeMax - rangeMin == 0)
				return 1;
			else
				return (value - rangeMin) / (rangeMax - rangeMin);

			//if need to remap to [X,Y] instead of [0, 1] will be: output = ((output_end - output_start) / (input_end - input_start)) * (input - input_start);
		}


        glm::vec3 RGBInterpolation::interpolateColor(float rangeMin, float rangeMax, float value, glm::vec3 color1, glm::vec3 color2)
		{
			value = remap(rangeMin, rangeMax, value);

            glm::vec3 color = (1 - value) * color1 + value * (color2);

			return color;
		}

}