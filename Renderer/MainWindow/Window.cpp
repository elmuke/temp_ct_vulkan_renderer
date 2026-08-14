//
// Created by Enrique on 06/06/2021.
//

#include <stdexcept>
#include <algorithm>
#include "Window.h"
#include <iostream>

namespace scraphat::render::vulkan
{
    Window::Window()
    {
        _extent = vk::Extent2D(0,0);
    }

    void Window::error_callback(int error, const char *description)
    {
        fprintf(stderr, "Error: %s\n", description);
    }

    void Window::setWindowParams(int sizeX, int sizeY, string windowName)
    {
        _windowName = windowName;
        _extent = vk::Extent2D(sizeX, sizeY);
    }

//--------------------------------------------------------------------------------------
// register the window and init it
// PURPOSE : Saves _instance handle and creates main window
//--------------------------------------------------------------------------------------
    bool Window::initWindow()
    {
#ifdef GLFW
        if (!glfwInit())
            throw exception("GLFW: error initializing Window");
        else
            _init = true;

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        _window = glfwCreateWindow(width, height, _windowName, NULL, NULL);
	    glfwHideWindow(_window);
        glfwSetWindowUserPointer(_window, this);
        manageErrors();
        glfwGetFramebufferSize(_window, (int *)&_extent.width, (int *)&_extent.height);
#else
// We initialize SDL and create a window with it.
        SDL_Init(SDL_INIT_VIDEO);
        auto ret = SDL_Vulkan_LoadLibrary(nullptr);

        if (ret == -1) {
            auto error = SDL_GetError();
            std::cerr << "SDL_Init error: " << error << std::endl;
            exit(-1);
        }

        SDL_WindowFlags window_flags = (SDL_WindowFlags)(SDL_WINDOW_VULKAN | SDL_WINDOW_HIDDEN);

        _window = SDL_CreateWindow
        (
                _windowName.c_str(),
                SDL_WINDOWPOS_UNDEFINED,
                SDL_WINDOWPOS_UNDEFINED,
                _extent.width,
                _extent.height,
                window_flags
        );

        if (_window == NULL)
        {
            auto error = SDL_GetError();
            assert(_window != NULL && error);
        }

#endif
        return _init;
    }

/*
*	Shows the previous created window defined by _hWnd and the way to show _wShowCmd
*/
    void Window::showW()
    {
        SDL_ShowWindow(_window);
    }

    void Window::manageErrors()
    {
#ifdef GLFW
        glfwSetErrorCallback(error_callback);
#else
#endif
    }

    vk::SurfaceKHR Window::createSurface(vk::Instance instance)
    {
        _instance = instance;

        VkSurfaceKHR surface;
#ifdef GLFW
        if (glfwCreateWindowSurface(_instance, _window, nullptr, &surface) != VK_SUCCESS)
            throw std::runtime_error("failed to create window surface!");
#else
        SDL_Vulkan_CreateSurface(_window, _instance, &surface);
#endif
        _surface = surface;
        return _surface;
    }

    vk::SurfaceKHR Window::getSurface()
    {
        return _surface;
    }

    vk::Extent2D Window::getExtent()
    {
        return _extent;
    }

#ifdef GLFW
    GLFWwindow *Window::getWindow()
    {
        return _window;
    }
#else
    SDL_Window *Window::getWindow()
    {
        return _window;
    }
#endif

    int Window::getFrameBufferWidth()
    {
        return _extent.width;
    }

    int Window::getFrameBufferHeight()
    {
        return _extent.height;
    }

    shared_ptr<std::vector<const char *>> Window::getExtensions(bool enableValidationLayers)
    {
#ifdef GLFW
        uint32_t glfwExtensionCount = 0;
        const char **glfwExtensions;
        glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

        shared_ptr<std::vector<const char *>> extensions = make_shared<std::vector<const char *>>(glfwExtensions,
                                                                                                  glfwExtensions +
                                                                                                  glfwExtensionCount);

        if (enableValidationLayers)
            extensions->push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

        return extensions;
#else
        shared_ptr<std::vector<const char *>> extensions = make_shared<std::vector<const char *>>();
        if (enableValidationLayers)
            extensions->push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        return extensions;
#endif
    }

    void Window::destroy()
    {
        if (!_destroyCalled)
        {
            vkDestroySurfaceKHR(_instance, _surface, nullptr);
#ifdef GLFW
            glfwDestroyWindow(_window);
            glfwTerminate();
#else
            SDL_DestroyWindow(_window);
#endif
            _destroyCalled = true;
        }
    }


    Window::~Window()
    {
        destroy();
    }

}