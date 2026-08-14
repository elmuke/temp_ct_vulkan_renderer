//
// Created by Enrique on 19/07/2021.
//

#ifndef VULKAN_RENDERER_FACE_H
#define VULKAN_RENDERER_FACE_H
namespace scraphat::render::vulkan
{
/**
 * Struct to represent a face of the model. Used only by the users of model, For DX11 the faces are an array of uint32_t
 */
	struct Face
	{
		uint32_t a;
		uint32_t b;
		uint32_t c;

		Face() = default;

		Face(const Face &) = default;

		Face &operator=(const Face &) = default;

		Face(Face &&) = default;

		Face &operator=(Face &&) = default;

		Face(uint32_t _a, uint32_t _b, uint32_t _c) : a(_a), b(_b), c(_c)
		{};

		explicit Face (const uint32_t *pArray) :
    		a(pArray[0]), b(pArray[1]), c(pArray[2])
		{}
	};
}
#endif //VULKAN_RENDERER_FACE_H
