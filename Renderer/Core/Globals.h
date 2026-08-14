#ifndef VULKAN_RENDERER_GLOBALS_H
#define VULKAN_RENDERER_GLOBALS_H


#include <Core/VKCore.h>
#include <Utils/StringUtils.h>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vk_mem_alloc.h>
#include <ResourcesManager/VKResources.h>
#include <Core/VKBufferTracker.h>
#include <spdlog/spdlog.h>

using namespace std;

namespace scraphat::render::vulkan
{
    class Globals
    {
    public:
        Globals();
        void setLogger(shared_ptr<spdlog::logger> logger);

        const shared_ptr<spdlog::logger> getLogger();

        void setWorkingPath(string workingPath);

        const string getShadersPath();

        const string getWorkingPath();

        const string getIBLWorkingPath();
        void setIBLWorkingPath(string iblWS);

        const shared_ptr<VKCore> getCore();
	    void setCore(shared_ptr<VKCore> vkCore);

	    void setResources(shared_ptr<VKResources> resources);

	    shared_ptr<VKResources> getResources();

	private:
        //working path as string
        string _workingPath;

        bool _iblOverrideWS = false;
        string _iblWorkingPath;

        shared_ptr<VKCore> _core;
        shared_ptr<VKResources> _resources;
        shared_ptr<spdlog::logger> _logger;
    };
}
#endif //VULKAN_RENDERER_GLOBALS_H