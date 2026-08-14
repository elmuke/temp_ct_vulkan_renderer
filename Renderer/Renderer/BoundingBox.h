//
// Created by Enrique on 7/7/2021.
//
#ifndef VULKAN_RENDERER_BOUNDINGBOX_H
#define VULKAN_RENDERER_BOUNDINGBOX_H
#include <limits>
using namespace std;
/**
 * Bounding box of a Model..
 */
namespace scraphat::render::vulkan {
    struct BoundingBox {
        float minX = (float) INT_MAX;
        float minY = (float) INT_MAX;
        float minZ = (float) INT_MAX;
        float maxX = (float) INT_MIN;
        float maxY = (float) INT_MIN;
        float maxZ = (float) INT_MIN;

        BoundingBox() = default;

        BoundingBox(const BoundingBox &) = default;

        BoundingBox &operator=(const BoundingBox &) = default;

        BoundingBox(BoundingBox &&) = default;

        BoundingBox &operator=(BoundingBox &&) = default;

        /*
        DirectX::XMFLOAT3 getCenter()
        {
            return { (maxX - minX) * 0.5f, (maxY - minY) * 0.5f, (maxZ - minZ) * 0.5f };
        }*/

        void update(float x, float y, float z) {
            if (x < minX)
                minX = x;

            if (x > maxX)
                maxX = x;

            if (y < minY)
                minY = y;

            if (y > maxY)
                maxY = y;

            if (z < minZ)
                minZ = z;

            if (z > maxZ)
                maxZ = z;
        }

        void merge(BoundingBox &bb) {
            if (minX > bb.minX)
                minX = bb.minX;

            if (maxX < bb.maxX)
                maxX = bb.maxX;

            if (minY > bb.minY)
                minY = bb.minY;

            if (maxY < bb.maxY)
                maxY = bb.maxY;

            if (minZ > bb.minZ)
                minZ = bb.minZ;

            if (maxZ < bb.maxZ)
                maxZ = bb.maxZ;
        }
    };
}
#endif //VULKAN_RENDERER_BOUNDINGBOX_H