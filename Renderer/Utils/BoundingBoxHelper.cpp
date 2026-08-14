#include "BoundingBoxHelper.h"
namespace scraphat::render::vulkan
{

		BoundingBox BoundingBoxHelper::getMinimunBBFitsAll(IModel::SVectorPtr models)
		{
			BoundingBox bb = models->at(0)->getBoundingBox();

			auto size = models->size();
			for (int i = 1; i < size; i++)
			{
				auto bb1 = models->at(i)->getBoundingBox();
				bb.merge(bb1);
			}
			return bb;
		}

}