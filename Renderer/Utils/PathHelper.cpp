#include "PathHelper.h"
#include <algorithm>

namespace scraphat::render::vulkan
{
    string PathHelper::getAbsolute(string relative)
    {
        std::replace( relative.begin(), relative.end(), '\\', '/' );
        auto path = fs::absolute(relative);

        // TODO: analyze Removed because on linux lowe/upper case matters
//        string toLower = "";
//        toLower.reserve(path.string().size());
//        for (int x = 0; x < path.string().size(); x++)
//            toLower.push_back(path.string().at(x));

        return path.string();
    }

    wstring PathHelper::getAbsolute(wstring relative)
    {
        auto path = fs::absolute(relative);

        wstring toLower = L"";
        toLower.reserve(path.string().size());
        for (int x = 0; x < path.string().size(); x++)
            toLower.push_back(tolower(path.wstring().at(x)));

        return toLower;
    }

    shared_ptr<vector<string>> PathHelper::getIBLIrradiancePath(string workingPath)
    {
        string irradiance = workingPath + IBL_DIR + "/" + IBL_IRRADIANCE_DIR + "/";
        shared_ptr<vector<string>> irradiancePaths = make_shared<vector<string>>();
        irradiancePaths->push_back(irradiance + IBL_IRRADIANCE_PICTURE_LEFT);
        irradiancePaths->push_back(irradiance + IBL_IRRADIANCE_PICTURE_RIGHT);
        irradiancePaths->push_back(irradiance + IBL_IRRADIANCE_PICTURE_TOP);
        irradiancePaths->push_back(irradiance + IBL_IRRADIANCE_PICTURE_BOTTOM);
        irradiancePaths->push_back(irradiance + IBL_IRRADIANCE_PICTURE_FRONT);
        irradiancePaths->push_back(irradiance + IBL_IRRADIANCE_PICTURE_BACK);
        return irradiancePaths;
    }

    shared_ptr<vector<string>> PathHelper::getIBLSkyBoxPath(string workingPath)
    {
        string skyBox = workingPath + IBL_DIR + "/" + IBL_CUBEBOX_DIR + "/";

        shared_ptr<vector<string>> skyBoxPath = make_shared<vector<string>>();
        skyBoxPath->push_back(skyBox + IBL_CUBEBOX_PICTURE_LEFT);
        skyBoxPath->push_back(skyBox + IBL_CUBEBOX_PICTURE_RIGHT);
        skyBoxPath->push_back(skyBox + IBL_CUBEBOX_PICTURE_TOP);
        skyBoxPath->push_back(skyBox + IBL_CUBEBOX_PICTURE_BOTTOM);
        skyBoxPath->push_back(skyBox + IBL_CUBEBOX_PICTURE_FRONT);
        skyBoxPath->push_back(skyBox + IBL_CUBEBOX_PICTURE_BACK);
        return skyBoxPath;
    }

    shared_ptr<unordered_map<int,shared_ptr<vector<string>>>> PathHelper::getIBLMonteCarloPath(string workingPath)
    {
        string montecarlo = workingPath + IBL_DIR + "/" + IBL_MONTECARLO_DIR + "/";
        shared_ptr<unordered_map<int,shared_ptr<vector<string>>>> mipPaths = make_shared<unordered_map<int,shared_ptr<vector<string>>>>();
        int size[5] = {1024, 512, 256, 128, 64};
        for (int i=0; i<5; ++i)
        {
            mipPaths->insert(pair<int, shared_ptr<vector<string>>>(size[i], make_shared<vector<string>>()));
            mipPaths->at(size[i])->reserve(6);
            mipPaths->at(size[i])->push_back(montecarlo + to_string(size[i])+"/"+IBL_MONTECARLO_PICTURE_LEFT);
            mipPaths->at(size[i])->push_back(montecarlo + to_string(size[i])+"/"+IBL_MONTECARLO_PICTURE_RIGHT);
            mipPaths->at(size[i])->push_back(montecarlo + to_string(size[i])+"/"+IBL_MONTECARLO_PICTURE_TOP);
            mipPaths->at(size[i])->push_back(montecarlo + to_string(size[i])+"/"+IBL_MONTECARLO_PICTURE_BOTTOM);
            mipPaths->at(size[i])->push_back(montecarlo + to_string(size[i])+"/"+IBL_MONTECARLO_PICTURE_FRONT);
            mipPaths->at(size[i])->push_back(montecarlo + to_string(size[i])+"/"+IBL_MONTECARLO_PICTURE_BACK);
        }
        return mipPaths;
    }

    string PathHelper::getIBLBDRFPath(string workingPath)
    {
        return workingPath+IBL_DIR + "/" + IBL_BDRF_DIR + "/" + IBL_BDRF_PICTURE_PATH;
    }

}