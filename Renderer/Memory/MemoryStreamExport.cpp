#include "MemoryStreamExport.h"
#include <cstdlib>
namespace scraphat::render::vulkan
{
    MemoryStreamExport::~MemoryStreamExport()
    {
        //need to be done because it is a memory reserved by the libjpeg library
        free(imageMemory);
    }

}