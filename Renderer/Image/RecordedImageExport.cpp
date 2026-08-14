//
// Created by Enrique on 12/01/2022.
//

#include "RecordedImageExport.h"
namespace scraphat::render::vulkan
{
    RecordedImageExport::RecordedImageExport(shared_ptr<AllocatedImage> image,
                                            vk::Format swapChainFormat,
                                            bool supportBlit)
    {
        this->image = image;
        this->swapChainFormat = swapChainFormat;
        this->supportBLit = supportBlit;
    }
}