//
// Created by Enrique on 7/7/2021.
//

#ifndef VULKAN_RENDERER_SSAO_TYPE_H
#define VULKAN_RENDERER_SSAO_TYPE_H
namespace scraphat::render::vulkan
{
    enum SSAO_TYPE
    {
        HEMISPHERE_SSAO, SPHERE_SSAO
    };

    enum SSAO_KERNEL_TYPE
    {
        RANDOM_KERNEL, POISSON_KERNEL
    };


}
#endif //VULKAN_RENDERER_SSAO_TYPE_H
