//
// Created by Enrique on 7/4/2021.
//

#ifndef VULKAN_RENDERER_EXTENSIONS_H
#define VULKAN_RENDERER_EXTENSIONS_H
#include <vulkan/vulkan.h>
#include <vulkan/vulkan.hpp>
//#include <vulkan/vulkan_win32.h>
namespace scraphat::render::vulkan
{
#ifdef NDEBUG
    const bool enableValidationLayers = false;
#else
    const bool enableValidationLayers = true;
#endif

    struct Extensions
    {
        static inline std::vector<const char *> DEVICE_EXTENSIONS = {
                VK_KHR_SWAPCHAIN_EXTENSION_NAME
        };

        static inline std::vector<const char *> VALIDATION_LAYERS = {
                "VK_LAYER_KHRONOS_validation",
                "VK_LAYER_LUNARG_standard_validation",
                "VK_LAYER_LUNARG_api_dump"
        };

        static std::vector<const char *> getRequiredExtensions()
        {
            uint32_t glfwExtensionCount = 0;
            const char **glfwExtensions;
            glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

            std::vector<const char *> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

            if (enableValidationLayers)
            {
                extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
                extensions.push_back(VK_KHR_WIN32_SURFACE_EXTENSION_NAME);
                extensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
                extensions.push_back(VK_EXT_DEBUG_REPORT_EXTENSION_NAME);
                extensions.push_back(VK_EXT_VALIDATION_FEATURES_EXTENSION_NAME);
            }

            return extensions;
        }

    };
}
#endif //VULKAN_RENDERER_EXTENSIONS_H
