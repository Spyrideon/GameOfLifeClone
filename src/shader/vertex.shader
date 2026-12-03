#version 330 core

layout (location = 0) in vec2 aPos;       // world coordinates (cells)
layout (location = 1) in vec2 aTexCoord;

uniform mat4 uViewProj;                   // world -> clip space, from Camera

out vec2 TexCoord;

void main()
{
    gl_Position = uViewProj * vec4(aPos, 0.0, 1.0);
    TexCoord = aTexCoord;
}
