#version 450 core
#extension GL_ARB_separate_shader_objects : enable
#include "../Def/BufferSlots.h"

//textures
//layout(set = CUBEBOX_SET_BINDING, binding = CUBEBOX_SET_TEXTURE_SAMPLER_SLOT) uniform samplerCube cubeMap;

//HDR textures
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_SAMPLER0_SLOT) uniform sampler hdrSampler;
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_ARRAY_SLOT) uniform texture2D temporalTextures[TEMPORAL_SET_TEXTURE_ARRAY_SIZE];


layout (location = 0) in vec3 inTexture;

//output write
layout (location = 0) out vec4 OUT_COLOR;


const vec2 invAtan = vec2(0.1591, 0.3183);
vec2 SampleSphericalMap(vec3 v)
{
    vec2 uv = vec2(atan(v.z, v.x), asin(v.y));
    //uv /= (2*3.1415, 3.1415);
    uv *= invAtan;
    uv += 0.5;
    return uv;
}

void main()
{
    vec2 uv = SampleSphericalMap(normalize(inTexture));
    uv.y = 1 - uv.y;
    //    vec3 envColor = texture(cubeMap, inTexture).rgb;
    //    envColor = envColor / (envColor + vec3(1.0));
    //    envColor = pow(envColor, vec3(1.0/2.2));

    //    OUT_COLOR = vec4(envColor, 1.0);
    OUT_COLOR = texture(sampler2D(temporalTextures[TEMPORAL_SET_SPHERICAL_MAP_SLOT], hdrSampler), uv);
}

