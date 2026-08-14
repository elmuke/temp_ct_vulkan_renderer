
#include "StringUtils.h"

namespace scraphat::render::vulkan
{
    glm::vec4 StringUtils::parseRGBA(string color)
    {
        float parsed[4] = {0, 0, 0, 0};
        glm::vec4 toReturn;
        size_t pos = 0, newPos = 0;
        int i = 0;
        do
        {
            newPos = color.find(",", pos);

            if (newPos != string::npos)
            {
                string sub = color.substr(pos, newPos - pos);
                float v = (float) atof(sub.c_str());
                parsed[i++] = v;
                pos = newPos + 1;
            }

        } while (newPos != string::npos);

        string sub = color.substr(pos, color.length() - pos);
        float v = (float) atof(sub.c_str());
        parsed[i++] = v;

        toReturn.x = parsed[0];
        toReturn.y = parsed[1];
        toReturn.z = parsed[2];
        toReturn.w = parsed[3];
        return toReturn;
    }

    glm::vec3 StringUtils::parseColor(string color)
    {
        float parsed[3] = {0, 0, 0};
        glm::vec3 toReturn;
        size_t pos = 0, newPos = 0;
        int i = 0;
        do
        {
            newPos = color.find(",", pos);

            if (newPos != string::npos)
            {
                string sub = color.substr(pos, newPos - pos);
                float v = (float) atof(sub.c_str());
                parsed[i++] = v;
                pos = newPos + 1;
            }

        } while (newPos != string::npos);

        string sub = color.substr(pos, color.length() - pos);
        float v = (float) atof(sub.c_str());
        parsed[i++] = v;

        toReturn.x = parsed[0];
        toReturn.y = parsed[1];
        toReturn.z = parsed[2];
        return toReturn;
    }

    string StringUtils::getStringFromColor(glm::vec4 color)
    {
        int r, g, b, a;
        r = convertFloatColorToInt(color.x);
        g = convertFloatColorToInt(color.y);
        b = convertFloatColorToInt(color.z);
        a = convertFloatColorToInt(color.w);

        return (std::to_string(r) + "," + std::to_string(g) + "," + std::to_string(b) + "," + std::to_string(a));
    }

    int StringUtils::convertFloatColorToInt(float color)
    {
        return (color >= 1.0 ? 255 : (color <= 0.0 ? 0 : (int)floor(color * 256.0)));
    }

    string StringUtils::getStringFromManyPath(shared_ptr<vector<string>> paths)
    {
        return paths->at(0);
    }
}
