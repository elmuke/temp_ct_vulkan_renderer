#pragma once
#include <Model/IModel.h>
namespace scraphat::render::vulkan
{
    class BoundingBoxHelper
    {
    public:
        BoundingBox getMinimunBBFitsAll(IModel::SVectorPtr models);
    };
}