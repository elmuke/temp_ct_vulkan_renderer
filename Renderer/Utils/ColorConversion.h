#pragma once
#include <glm/glm.hpp>

using namespace std;
namespace scraphat::render::vulkan
{
		class ColorConversion
		{
		public:
			//remove gamma correction
			static glm::vec4 convertSRGBtoRGB(glm::vec4 color, double originalGammaPow = 2.2f);

			static glm::vec3 convertSRGBtoRGB(glm::vec3 color, double originalGammaPow = 2.2f);

			//add gamma correction
			static glm::vec4 convertRGBtoSRGB(glm::vec4 color, double gammaCorrectionPow = (double)1/(double)2.2f);
		};

}