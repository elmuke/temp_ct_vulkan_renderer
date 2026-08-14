#pragma once
/*
	type to shader to execute
	*/
namespace scraphat::render::vulkan
{
    enum class RENDER_MODEL_TYPE
    {
        RENDER_FLAT, RENDER_PBR, RENDER_DIFFUSE_MIXED, RENDER_INTERPOLATED_COLOR_VERTEX
    };
}