#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aUV;


uniform float uTime;

out vec4 ourColor;
out vec2 uv;

void main()
{
    vec3 animatedPos = aPos;


    ourColor = aColor;
  
    uv = aUV;
    gl_Position = vec4(animatedPos, 1.0);
}