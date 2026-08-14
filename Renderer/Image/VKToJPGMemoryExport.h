#pragma once
#include "ImageExport.h"
#include <string>
#include <memory>
#include <jpeglib.h>
#include "Memory/MemoryStreamExport.h"
#include <Core/Globals.h>
using namespace std;

namespace scraphat::render::vulkan::image
{
        class VKToJPGMemoryExport: public ImageExport
        {
        public:

            //constructor
            VKToJPGMemoryExport(shared_ptr<Globals> globals);
            void setQuality(int quality);
            void setBoundingBox(int startHeight, int startWidth, int endHeight, int endWidth);
            void calculateBoundingBox(bool calcBB);
            //save the image
            int save();

            shared_ptr<MemoryStreamExport> getImage();

        private:
            J_COLOR_SPACE _colorSpace = JCS_EXT_BGRA;
            int _amountChannels = 4;
            int _quality = 85;

            shared_ptr<MemoryStreamExport> _imageToExport = nullptr;

            unsigned long _imageSize = 0;

            bool _useBB = false , _calcBB = false;
            MemoryStreamExport::BoundingBox _bb = {};

            void writeBGRAToJPG();

            void writeBGRAToJPGWithBB();

            void calculateBoundingBoxBGRA(unsigned char* textPtr);
        };
}

