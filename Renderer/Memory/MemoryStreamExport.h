#pragma once
#include <vector>
#include <memory>
#include <limits>
//#include <bits/stdc++.h>

namespace scraphat::render::vulkan
{
    /*
    Class representing the Memory Stream of an Image
    */
    class MemoryStreamExport
    {
    public:
        //to know the format of the imageMemory(binary memory)
        enum MEMORY_IMAGE_FORMAT {MEMORY_JPG, MEMORY_PNG, MEMORY_RGBA};

        //array of images in binary..
        typedef std::shared_ptr<std::vector<std::shared_ptr< MemoryStreamExport>>> ArrayOfMemoryStreamImages;

        //To know the bounding box of the _image respect to its original size
        struct BoundingBox
        {
            int hmin = std::numeric_limits<int>::max(), wmin = std::numeric_limits<int>::max(), hmax = std::numeric_limits<int>::min(), wmax = std::numeric_limits<int>::min();
        };

        BoundingBox boundingBox;

        //size in bytes
        int imageSize;

        //pointer to memory
        unsigned char* imageMemory;

        // _image format
        MEMORY_IMAGE_FORMAT imageFormat;

        //destroyer
        ~MemoryStreamExport();
    };
}
