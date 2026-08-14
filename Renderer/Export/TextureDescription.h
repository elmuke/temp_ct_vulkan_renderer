#pragma once
#include <string>
#include <glm/glm.hpp>
using namespace std;


/*The texture description:
type -> the texture type (Path or Color)

When type is path:
path -> the path to the texture when type is TYPE_FILE_PATH
format -> the texture format when is not a color (RGB or SRGB)

WHEN type is Color:
color -> will be used to build a texture of size 1x1 with the color..
*/
namespace scraphat::render::vulkan
{
    struct TextureDescription
    {
        enum class TEXTURE_DESC_CONFIG
        {
            TYPE_FILE_PATH, TYPE_COLOR
        };


        enum class TEXTURE_DESC_FORMAT
        {
            TEXTURE_RGB, TEXTURE_SRGB
        };

        TEXTURE_DESC_CONFIG type;
        string path;
        TEXTURE_DESC_FORMAT format;
        glm::vec4 color;


        TextureDescription(string textPath, TEXTURE_DESC_FORMAT textFormat)
        {
            path = textPath;
            format = textFormat;
            type = TEXTURE_DESC_CONFIG::TYPE_FILE_PATH;
        }

        TextureDescription(glm::vec4 textColor)
        {
            path = "";
            format = TEXTURE_DESC_FORMAT::TEXTURE_SRGB;
            type = TEXTURE_DESC_CONFIG::TYPE_COLOR;
            color = textColor;
        }
    };
}