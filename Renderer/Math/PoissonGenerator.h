#ifndef VULKAN_RENDERER_POISSONGENERATOR_H
#define VULKAN_RENDERER_POISSONGENERATOR_H
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <glm/glm.hpp>

using namespace std;

namespace scraphat::render::vulkan
{
		/*
            Poisson generator class for 2D and 3D
            Main algorithm taken from: github
		*/
		class PoissonGenerator
		{
			const int TRY_LIMIT = 1000;
			const float FACTOR = 0.75f;

			enum FORMAT
			{
				FORMAT_SPACE_SEPARATED,
				FORMAT_COMMA_SEPARATED,
				FORMAT_CPP_CODE,
			};

			/*
			 * 2D Data Structure for Poisson generator
			 * */
			class Pred_2D
			{
			private:
                glm::vec4 m_Point;
				float m_Epsilon;

			public:
				Pred_2D(glm::vec4 Point, float Epsilon) : m_Point(Point), m_Epsilon(Epsilon) { }

				bool operator () (glm::vec4 x)
				{
					float Distance = sqrtf(
						(m_Point.x - x.x) * (m_Point.x - x.x) +
						(m_Point.y - x.y) * (m_Point.y - x.y));
					return (Distance <= m_Epsilon);
				}
			};

			/*
			 * 3D Data Structure for Poisson generator
			 * */
			class Pred_3D
			{
			private:
				glm::vec4 m_Point;
				float m_Epsilon;

			public:
				Pred_3D(glm::vec4 Point, float Epsilon) : m_Point(Point), m_Epsilon(Epsilon) { }

				bool operator () (glm::vec4 x)
				{
					float Distance = sqrtf(
						(m_Point.x - x.x) * (m_Point.x - x.x) +
						(m_Point.y - x.y) * (m_Point.y - x.y) +
						(m_Point.z - x.z) * (m_Point.z - x.z));
					return (Distance <= m_Epsilon);
				}
			};

			/*
			 * Generat 2D Poisson
			 * */
			void generate2D();

			/*
			 * Generate 3D Poisson
			 * */
			void generate3D();

			vector<glm::vec4> _poissonPts;
			int _dimension;
			int _amount;

			//distance to center..
			float _epsilon;

		public:
			PoissonGenerator(int dimension, int amount);
			void generate();
			void setDistance(float epsilon);
			vector<glm::vec4> getPoints();
		};

}
#endif //VULKAN_RENDERER_POISSONGENERATOR_H