#pragma once
#include <string>
#include <filesystem>
#include <unordered_map>
#include <Def/IBLPath.h>
#include <vector>
namespace fs = std::filesystem;
using namespace std;
namespace scraphat::render::vulkan
{
		class PathHelper
		{
		public:
			static string getAbsolute(string relative);
			static wstring getAbsolute(wstring relative);
			static shared_ptr<vector<string>> getIBLIrradiancePath(string workingPath);
            static shared_ptr<vector<string>> getIBLSkyBoxPath(string workingPath);
            static shared_ptr<unordered_map<int,shared_ptr<vector<string>>>> getIBLMonteCarloPath(string workingPath);
            static string getIBLBDRFPath(string workingPath);
		};

}