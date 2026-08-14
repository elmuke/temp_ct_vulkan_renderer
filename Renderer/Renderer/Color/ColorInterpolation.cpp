#include "ColorInterpolation.h"

namespace scraphat::render::vulkan
{
		ColorInterpolation::ColorValuePair::ColorValuePair(float v, float r, float g, float b)
		{
		    color = {r,g,b};
			value = v;
		}

		ColorInterpolation::ColorValuePair::ColorValuePair()
		{
            color = {0,0,0};
			value = 0;
		}

		ColorInterpolation::ColorInterpolation()
		{
			_rangeMin = std::numeric_limits<float>::max();
			_rangeMax = std::numeric_limits<float>::min();
		}

		ColorInterpolation::ColorInterpolation(const ColorInterpolation& copy)
		{
			size_t size = copy._colors.size();
			_colors.reserve(size);
			for (int i = 0; i < size; i++)
				_colors.push_back(copy._colors.at(i));

			_rangeMin = copy._rangeMin;
			_rangeMax = copy._rangeMax;
			_enableInterpolation = _enableInterpolation;
		}

		void ColorInterpolation::addSortedColorPair(ColorInterpolation::ColorValuePair colorPair)
		{
			if (colorPair.value < _rangeMin)
				_rangeMin = colorPair.value;

			if (colorPair.value > _rangeMax)
				_rangeMax = colorPair.value;

			_colors.push_back(colorPair);
		}

		void  ColorInterpolation::enableInterpolation(bool enable)
		{
			_enableInterpolation = enable;
		}

		int ColorInterpolation::binSearch(float value)
		{
			unsigned int start = 0, end = (unsigned int)_colors.size()-1;
			unsigned int idx;
			while (end > start)
			{
				idx = (start + end) / 2;
				if (value >= _colors.at(idx).value)
					start = idx+1;
				else
					end = idx;
			}
			return start;
		}

        glm::vec3 ColorInterpolation::getColor(float value)
		{
			if (value > _colors.at(_colors.size() - 1).value)
				return _colors.at(_colors.size() - 1).color;

			if (value < _colors.at(0).value)
				return _colors.at(0).color;

			int idx = binSearch(value);
			int idx1 = idx - 1;
			if (idx <= 0)
			{
				idx = 0;
				idx1 = 0;
				return _colors.at(idx1).color;
			}

			if (idx > _colors.size() - 1)
			{
				idx = (int)_colors.size() - 1;
				idx1 = (int)_colors.size() - 1;
				return _colors.at(idx1).color;
			}

			//if interpolation is disabled then do not interpolate
			//else interpolate the values..
			if (_enableInterpolation)
				return RGBInterpolation::interpolateColor(_colors.at(idx1).value, _colors.at(idx).value, value, _colors.at(idx1).color, _colors.at(idx).color);
			else
				if (_colors.at(idx).value == value)
					return _colors.at(idx).color;
				else
					return _colors.at(idx1).color;
				
				
		}

		size_t ColorInterpolation::getSize()
		{
			return _colors.size();
		}

}