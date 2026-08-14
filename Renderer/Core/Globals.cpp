#include "Globals.h"
namespace scraphat::render::vulkan
{
	Globals::Globals()
	{
		//_core = make_shared<VKCore>();
	}

    void Globals::setLogger(shared_ptr<spdlog::logger> logger)
    {
	    _logger = logger;
    }

    const shared_ptr<spdlog::logger> Globals::getLogger()
    {
        return _logger;
    }

    const shared_ptr<VKCore> Globals::getCore()
	{
		return _core;
	}

	void Globals::setCore(shared_ptr<VKCore> vkCore)
	{
		_core = vkCore;
	}

	void Globals::setResources(shared_ptr<VKResources> resources)
	{
		_resources = resources;
	}

    void Globals::setWorkingPath(string workingPath)
    {
	    _workingPath = workingPath;
	    if (workingPath.at(workingPath.size()-1) != '/' &&
	        workingPath.at(workingPath.size()-1) != '\\')
                _workingPath = "/";

	    if (!_iblOverrideWS)
	        _iblWorkingPath = _workingPath;
    }

    const string Globals::getShadersPath()
    {
        return _workingPath + "Shaders/";
    }

    const string Globals::getWorkingPath()
    {
        return _workingPath;
    }

    const string Globals::getIBLWorkingPath()
    {
        return _iblWorkingPath;
    }

    void Globals::setIBLWorkingPath(string iblWS)
    {
	    _iblOverrideWS = true;
        _iblWorkingPath = iblWS;
        if (iblWS.at(iblWS.size()-1) != '/' &&
            iblWS.at(iblWS.size()-1) != '\\')
            _iblWorkingPath = "/";
    }

    shared_ptr<VKResources> Globals::getResources()
    {
        return _resources;
    }
}