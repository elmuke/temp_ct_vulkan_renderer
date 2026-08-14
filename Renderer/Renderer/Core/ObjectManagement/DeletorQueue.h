//
// Created by Enrique on 15/02/2022.
//

#ifndef VULKAN_RENDERER_DELETORQUEUE_H
#define VULKAN_RENDERER_DELETORQUEUE_H
#include <vulkan/vulkan.hpp>
#include <deque>
#include <memory>
#include <vk_mem_alloc.h>
#include "ObjectDestroyerBase.h"
using namespace std;

namespace scraphat::render::vulkan
{
    class DeletorQueue
    {
    public:
        void push(shared_ptr<ObjectDestroyerBase> d)
        {
#pragma omp critical(DeletorQueue)
            _queue.push_back(d);
        }

        void flush()
        {
            // reverse iterate the deletion queue to execute all the functions
            for (auto it = _queue.rbegin(); it != _queue.rend(); it++)
            {
                it->get()->destroy();
            }
            _queue.clear();
        }

        ~DeletorQueue()
        {

        }

    private:
        std::deque<shared_ptr<ObjectDestroyerBase>> _queue;
    };
}

#endif //VULKAN_RENDERER_DELETORQUEUE_H
