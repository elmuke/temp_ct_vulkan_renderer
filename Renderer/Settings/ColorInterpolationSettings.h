#pragma once
#include <stdexcept>
#include <string>
#include <chrono>
#include <stdio.h>
#include "IniReader/INIReader.h"
#include <vector>
#include <memory>
#include <Utils/StringUtils.h>
#include <Def/MEDIAN_FILTER_TYPE_DEFS.h>
#include <Renderer/Color/ColorInterpolation.h>

using namespace std;

namespace scraphat::render::vulkan
{
		/*
		Median filter settings class:
		reads the Median filter attributes from the INIReader object..
		*/
		class ColorInterpolationSettings
		{
		public:
			const int MAX_COLORS = 10;
			const string SETTING_NAME = "ColorInterpolation";
			const string CI_SETTINGS[15] = { "mediansize", "mediantype", "medianenabled", 
											"medianpoissonradius","stopsize", "colorstop", "valuestop", 
											"contrastfactor", "contrastenabled", "pbrdiffusecolor", "overlayfactor", 
											"gaussenabled", "gausssize","gaussrho", "discreteenabled"};
			enum MEDIAN_ENUM { MEDIAN_FILTER_SIZE, MEDIAN_FILTER_TYPE, MEDIAN_ENABLED, 
								MEDIAN_POISSON_RADIUS, COLORSIZE, COLORSTOP, VALUESTOP, 
								CONTRAST_FACTOR, CONTRAST_ENABLED, PBR_DIFFUSE_COLOR, OVERLAY_FACTOR,
								GAUSS_ENABLED, GAUSS_SIZE, GAUSS_RHO, DISCRETE_ENABLED};

			int colorSize = 3;
			int size = 3;
			float highContrastFactor = 1;
            glm::vec4 pbrDiffuseBaseColor = {0.5,0.5,0.5,1};
			float overlayFactor = 1;
			bool medianEnabled = true;
			float medianPoissonRadius = 1.0f;
			bool gaussEnabled = true;
			int gaussSize = 16;
			float gaussRho = 3.0f;
			bool highContrastEnabled = true;
			bool discreteEnabled = false;

			//SQUARED
			//POISSON
            MEDIAN_FILTER_TYPE_DEFS medianType = MEDIAN_FILTER_TYPE_DEFS::MEDIAN_MULTIPASS_SQUARED;

			vector<ColorInterpolation::ColorValuePair> colors;

			void read(INIReader& iniReader);

			ColorInterpolationSettings();
		};
	}


