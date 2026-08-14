//
// Created by Enrique on 06/06/2021.
//
#undef GLFW
#ifdef GLFW
#define GLFW_INCLUDE_VULKAN
#define VK_USE_PLATFORM_WIN32_KHR
#define GLFW_EXPOSE_NATIVE_WIN32
#include <glfw3.h>
#include <glfw3native.h>
#else
#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>
#endif

#include <vulkan/vulkan.hpp>

#include <memory>
#include <string>
#include <exception>
#include <vector>
using namespace std;

#ifndef VULKAN_RENDERER_WINDOW_H
#define VULKAN_RENDERER_WINDOW_H

namespace scraphat::render::vulkan
{
    class Window
    {
    public:
        Window();

        void setWindowParams(int sizeX, int sizeY, string windowName);

        //--------------------------------------------------------------------------------------
        // register the window and init it
        // PURPOSE : Saves _instance handle and creates main window
        //--------------------------------------------------------------------------------------
        bool initWindow();

        /*
        *	Shows the previous created window defined by _hWnd and the way to show _wShowCmd
        */
        void showW();

        void manageErrors();

        //create a vulkan surface to draw on it..
        vk::SurfaceKHR createSurface(vk::Instance _instance);

        vk::SurfaceKHR getSurface();

        vk::Extent2D getExtent();

#ifdef GLFW
        GLFWwindow *getWindow();
#else
        SDL_Window *getWindow();
#endif

        //required extensions for Vulkan
        static shared_ptr<vector<const char *>> getExtensions(bool enableValidationLayers);

        int getFrameBufferWidth();

        int getFrameBufferHeight();

        static void error_callback(int error, const char *description);

        void destroy();

        ~Window();

    private:
#ifdef GLFW
        GLFWwindow *_window;
#else
        SDL_Window *_window;
#endif
        vk::SurfaceKHR _surface;
        vk::Instance _instance;
        vk::Extent2D _extent;

        //The window name.If the window style specifies a title bar, the window title pointed to by lpWindowName is displayed in the title bar
        string _windowName;
        bool _init = false;
        bool _destroyCalled = false;
    };

}
#endif //VULKAN_RENDERER_WINDOW_H
