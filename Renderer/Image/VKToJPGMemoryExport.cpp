#include "VKToJPGMemoryExport.h"

namespace scraphat::render::vulkan::image
{

    VKToJPGMemoryExport::VKToJPGMemoryExport(shared_ptr<Globals> globals) :
        ImageExport(globals)
    {

    }

    void VKToJPGMemoryExport::setQuality(int quality)
    {
        _quality = quality;
    }

    void VKToJPGMemoryExport::setBoundingBox(int startWidth, int startHeight, int endWidth, int endHeight)
    {
        _bb.hmin = startHeight;
        _bb.hmax = endHeight;
        _bb.wmin = startWidth;
        _bb.wmax = endWidth;
        _useBB = true;
    }

    void VKToJPGMemoryExport::calculateBoundingBox(bool calcBB)
    {
        _calcBB = calcBB;
    }

    //save the image
    int VKToJPGMemoryExport::save()
    {
        _colorSpace = JCS_EXT_BGRA;
        _amountChannels = 4;
        if (_calcBB || _useBB)
            writeBGRAToJPGWithBB();
        else
            writeBGRAToJPG();

        return 0;
    }

    shared_ptr<MemoryStreamExport> VKToJPGMemoryExport::getImage()
    {
        return _imageToExport;
    }

    void VKToJPGMemoryExport::calculateBoundingBoxBGRA(unsigned char* textPtr)
    {
        // ppm binary pixel data
        unsigned char r, g, b;
        //first pixels are the background..
        r = textPtr[2];
        g = textPtr[1];
        b = textPtr[0];

        int width = _inputTexture->image->vkExtent.width;
        int height = _inputTexture->image->vkExtent.height;
        int hIdx = 0;
        for (int i = 0; i < height; i++)
        {
            int wIdx = 0;
            for (int j = 0; j < width; j++)
            {
                if (r != textPtr[hIdx + wIdx + 2] ||
                    g != textPtr[hIdx + wIdx + 1] ||
                    b != textPtr[hIdx + wIdx])
                {
                    if (i > _bb.hmax)
                        _bb.hmax = i;

                    if (i < _bb.hmin)
                        _bb.hmin = i;

                    if (j > _bb.wmax)
                        _bb.wmax = j;

                    if (j < _bb.wmin)
                        _bb.wmin = j;
                }
                wIdx += 4;
            }
            hIdx += _subResourceLayout.rowPitch;
        }
        ++_bb.wmin;
        ++_bb.wmax;
        ++_bb.hmin;
        ++_bb.hmax;

    }

    //
    // Encodes a 256 Greyscale image to JPEG directly to a memory buffer
    // libJEPG will malloc() the buffer so the caller must free() it when
    // they are finished with it.

    void  VKToJPGMemoryExport::writeBGRAToJPG()
    {
        unsigned char* textPtr = _texturePtr;
        _imageSize = _inputTexture->image->vkExtent.width * _inputTexture->image->vkExtent.height;
        int width = _inputTexture->image->vkExtent.width;
        int height = _inputTexture->image->vkExtent.height;

        unsigned char* image = (unsigned char*)malloc(_imageSize);

        //unsigned char..
        int _textureRowSize = _subResourceLayout.rowPitch / sizeof(unsigned char);

        struct jpeg_compress_struct cinfo;
        struct jpeg_error_mgr jerr;

        JSAMPROW row_pointer[1];
        //int row_stride;

        cinfo.err = jpeg_std_error(&jerr);

        jpeg_create_compress(&cinfo);
        cinfo.image_width = width;
        cinfo.image_height = height;

        //_imageSize = _textureDesc.Width * _textureDesc.Height * _amountChannels;

        // Input is greyscale, 1 byte per pixel
        cinfo.input_components = _amountChannels;
        cinfo.in_color_space = _colorSpace;

        jpeg_set_defaults(&cinfo);
        jpeg_set_quality(&cinfo, _quality, TRUE);

        //
        //
        // Tell libJpeg to encode to memory, this is the bit that's different!
        // Lib will alloc buffer.
        //
        jpeg_mem_dest(&cinfo, &image, &_imageSize);

        jpeg_start_compress(&cinfo, TRUE);

        // 1 BPP
        //row_stride = width;

        // Encode
        while (cinfo.next_scanline < cinfo.image_height) {
            row_pointer[0] = &textPtr[cinfo.next_scanline * _textureRowSize];
            jpeg_write_scanlines(&cinfo, row_pointer, 1);
        }

        jpeg_finish_compress(&cinfo);
        //cinfo.dest->empty_output_buffer(&cinfo);
        /*if (_image != NULL)
        {
            free(_image);
        }*/
        jpeg_destroy_compress(&cinfo);

        _imageToExport = make_shared<MemoryStreamExport>();
        _imageToExport->imageMemory = image;
        _imageToExport->imageSize = _imageSize;
        _imageToExport->imageFormat = MemoryStreamExport::MEMORY_IMAGE_FORMAT::MEMORY_JPG;
        _imageToExport->boundingBox.hmin = 0;
        _imageToExport->boundingBox.wmin = 0;
        _imageToExport->boundingBox.hmax = height;
        _imageToExport->boundingBox.wmax = width;

    }

    void VKToJPGMemoryExport::writeBGRAToJPGWithBB()
    {
        unsigned char* textPtr = _texturePtr;
        _imageSize = _inputTexture->image->vkExtent.width * _inputTexture->image->vkExtent.height;

        unsigned char* image = (unsigned char*)malloc(_imageSize);

        //unsigned char..
        int _textureRowSize = _subResourceLayout.rowPitch / sizeof(unsigned char);

        if (_calcBB)
            calculateBoundingBoxBGRA(textPtr);

        struct jpeg_compress_struct cinfo;
        struct jpeg_error_mgr jerr;

        JSAMPROW row_pointer[1];
        //int row_stride;

        cinfo.err = jpeg_std_error(&jerr);

        jpeg_create_compress(&cinfo);
        int height = _bb.hmax - _bb.hmin;
        int width = _bb.wmax - _bb.wmin;

        cinfo.image_width = width;
        cinfo.image_height = height;

        //_imageSize = _textureDesc.Width * _textureDesc.Height * _amountChannels;

        // Input is greyscale, 1 byte per pixel
        cinfo.input_components = _amountChannels;
        cinfo.in_color_space = _colorSpace;

        jpeg_set_defaults(&cinfo);
        jpeg_set_quality(&cinfo, _quality, TRUE);

        //
        //
        // Tell libJpeg to encode to memory, this is the bit that's different!
        // Lib will alloc buffer.
        //
        jpeg_mem_dest(&cinfo, &image, &_imageSize);

        jpeg_start_compress(&cinfo, TRUE);

        int wIdx, hIdx;
        wIdx = _bb.wmin;
        hIdx = _bb.hmin;

        // Encode
        while (cinfo.next_scanline < cinfo.image_height)
        {
            row_pointer[0] = &textPtr[_textureRowSize * hIdx++ + wIdx * 4];
            jpeg_write_scanlines(&cinfo, row_pointer, 1);
        }

        jpeg_finish_compress(&cinfo);
        jpeg_destroy_compress(&cinfo);

        _imageToExport = make_shared<MemoryStreamExport>();
        _imageToExport->imageMemory = image;
        _imageToExport->imageSize = _imageSize;
        _imageToExport->imageFormat = MemoryStreamExport::MEMORY_IMAGE_FORMAT::MEMORY_JPG;
        _imageToExport->boundingBox = _bb;

    }
}