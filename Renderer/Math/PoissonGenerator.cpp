#include <glm/glm.hpp>
#include "PoissonGenerator.h"
#include <Math/Ticks.h>
namespace scraphat::render::vulkan
{
		PoissonGenerator::PoissonGenerator(int dimension, int amount)
		{
			_poissonPts.reserve(amount);
			_dimension = dimension;
			_amount = amount;
			_epsilon = 0.5f;
		}

		void PoissonGenerator::generate2D()
		{
			int Tries;
			glm::vec4 NewPoint;
			float Epsilon = _epsilon;

			while ((int)_poissonPts.size() < _amount)
			{
				Tries = 0;

				do
				{
					NewPoint = glm::vec4(
						(float)rand() / (float)RAND_MAX,
						(float)rand() / (float)RAND_MAX,
						0,
						0);
					Tries++;
				} while (std::find_if(_poissonPts.begin(), _poissonPts.end(), Pred_2D(NewPoint, Epsilon)) != _poissonPts.end() && Tries < TRY_LIMIT);

				if (Tries < TRY_LIMIT)
					_poissonPts.push_back(NewPoint);
				else
					Epsilon *= FACTOR;
			}
		}

		void PoissonGenerator::generate3D()
		{
			int Tries;
			glm::vec4 NewPoint;
			float Epsilon = _epsilon;

			while ((int)_poissonPts.size() < _amount)
			{
				Tries = 0;

				do
				{
					NewPoint = glm::vec4(
						(float)rand() / (float)RAND_MAX,
						(float)rand() / (float)RAND_MAX,
						(float)rand() / (float)RAND_MAX,
						0);
					Tries++;
				} while (std::find_if(_poissonPts.begin(), _poissonPts.end(), Pred_3D(NewPoint, Epsilon)) != _poissonPts.end() && Tries < TRY_LIMIT);

				if (Tries < TRY_LIMIT)
					_poissonPts.push_back(NewPoint);
				else
					Epsilon *= FACTOR;
			}
		}

		void PoissonGenerator::generate()
		{
			srand(Ticks::getTickCount());
			if (_dimension == 2)
				generate2D();
			else
				if (_dimension == 3)
					generate3D();
		}

		void PoissonGenerator::setDistance(float epsilon)
		{
			_epsilon = epsilon;
		}

		vector<glm::vec4> PoissonGenerator::getPoints()
		{
			return _poissonPts;
		}

}