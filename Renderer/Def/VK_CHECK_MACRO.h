//
// Created by Enrique on 18/07/2021.
//

#ifndef VULKAN_RENDERER_VK_CHECK_MACRO_H
#define VULKAN_RENDERER_VK_CHECK_MACRO_H

//we want to immediately abort when there is an error. In normal engines this would give an error message to the user, or perform a dump of state.
using namespace std;
namespace scraphat::render::vulkan
{
#define VK_CHECK(x)                                                 \
    do                                                              \
    {                                                               \
        vk::Result err = x;                                           \
        if (err != vk::Result::eSuccess)                             \
        {                                                           \
            std::cout <<"Detected Vulkan error: " << err << std::endl; \
            abort();                                                \
        }                                                           \
    } while (0)
}
#endif //VULKAN_RENDERER_VK_CHECK_MACRO_H
