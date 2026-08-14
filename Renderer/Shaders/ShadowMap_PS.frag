#version 450 core

//input
layout (location = 0) in vec4 inPosition;

//output write
layout (location = 0) out vec4 OUT_COLOR;

void main()
{
    vec4 position = inPosition / inPosition.w;
    OUT_COLOR = vec4(position.z, position.y, position.x, 1.0f);
}