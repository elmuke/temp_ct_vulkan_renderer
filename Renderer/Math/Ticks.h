//
// Created by Enrique on 01/10/2021.
//

#ifndef VULKAN_RENDERER_TICKS_H
#define VULKAN_RENDERER_TICKS_H
#include <chrono>
#include <ctime>

using namespace std;
namespace scraphat::render::vulkan
{
    class Ticks
    {
    public:
        static long long unsigned int getTickCount()
        {
            std::chrono::time_point<std::chrono::steady_clock> t = std::chrono::steady_clock::now();
            long long unsigned int ticks = t.time_since_epoch().count();
            return ticks;
        }
    };

}

#endif //VULKAN_RENDERER_TICKS_H
