#pragma once
#include "Math/RGBInterpolation.h"
#include <vector>
#include <glm/glm.hpp>

using namespace std;

namespace scraphat::render::vulkan
{
    class ColorInterpolation
    {
        //default range to map 0 to 1
    public:
        struct ColorValuePair
        {
            float value;
            glm::vec3 color;

            ColorValuePair(float value, float r, float g, float b);
            ColorValuePair();
        };

    private:
        vector<ColorValuePair> _colors;
        float _rangeMin = (float)std::numeric_limits<float>::max(), _rangeMax = std::numeric_limits<float>::min();
        bool _enableInterpolation = true;

        int binSearch(float value);

    public:
        ColorInterpolation();
        ColorInterpolation(const ColorInterpolation& copy);
        void addSortedColorPair(ColorInterpolation::ColorValuePair colorPair);
        void enableInterpolation(bool enable);


        glm::vec3 getColor(float value);

        size_t getSize();
    };


}