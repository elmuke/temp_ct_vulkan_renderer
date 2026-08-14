#pragma once
#include <string>
#include <glm/glm.hpp>
#include <vector>
#include <memory>
using namespace std;
namespace scraphat::render::vulkan
{
    class StringUtils
    {
    public:

        static glm::vec4 parseRGBA(string color);
        static glm::vec3 parseColor(string color);

        static string getStringFromColor(glm::vec4 color);

        static int convertFloatColorToInt(float color);

        //TODO: improve it to take into account all paths instead of the first one
        static string getStringFromManyPath(shared_ptr<vector<string>> paths);
    };
}