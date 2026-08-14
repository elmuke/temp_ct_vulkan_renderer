//
// Created by Enrique on 30/10/2021.
//

#ifndef VULKAN_RENDERER_BUFFER_H
#define VULKAN_RENDERER_BUFFER_H
#include <vector>
#include <Renderer/Core/BufferManager.h>

using namespace std;
namespace scraphat::render::vulkan
{
    template<class T>
    class Buffer
    {
    public:
        Buffer(shared_ptr<Globals> globals, int maxAmountInstances);

        void set(T buffer);

        void set(int idx, T buffer);

        T* get();

        T* get(int idx);

        shared_ptr<BufferManager> getBufferManager();

    protected:
        vector<T> _buffers;
        shared_ptr<BufferManager> _buffMan;
    };
}

#include "BufferImplementation.h"

#endif //VULKAN_RENDERER_BUFFER_H
