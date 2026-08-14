#include "ColorConversion.h"


namespace scraphat::render::vulkan
{
    glm::vec4 ColorConversion::convertSRGBtoRGB(glm::vec4 color, double originalGammaPow)
    {
        return glm::vec4((float)pow(color.x, originalGammaPow), (float)pow(color.y, originalGammaPow), (float)pow(color.z, originalGammaPow), color.w);
    }

    glm::vec3 ColorConversion::convertSRGBtoRGB(glm::vec3 color, double originalGammaPow)
    {
        return glm::vec3((float)pow(color.x, originalGammaPow), (float)pow(color.y, originalGammaPow), (float)pow(color.z, originalGammaPow));
    }

    glm::vec4 ColorConversion::convertRGBtoSRGB(glm::vec4 color, double gammaCorrectionPow)
    {
        return glm::vec4((float)pow(color.x, gammaCorrectionPow), (float)pow(color.y, gammaCorrectionPow), (float)pow(color.z, gammaCorrectionPow), color.w);
    }
}
