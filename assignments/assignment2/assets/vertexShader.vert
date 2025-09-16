#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aUV;


uniform float uTime;

out vec4 ourColor;
out vec2 UV;

void main()
{
    vec3 animatedPos = aPos;

    /*float angle = uTime * 2.0;
    float cosA = cos(angle);
    float sinA = sin(angle);

    animatedPos.x = aPos.x * cosA - aPos.y * sinA;
    animatedPos.y = aPos.x * sinA + aPos.y * cosA;

    gl_Position = vec4(animatedPos, 1.0);

    vec3 animatedColor = aColor;

    animatedColor.r = aColor.r * (0.5 + 0.5 * sin(uTime * 2.0));
    animatedColor.g = aColor.g * (0.5 + 0.5 * sin(uTime * 2.5));
    animatedColor.b = aColor.b * (0.5 + 0.5 * sin(uTime * 3.0));*/
    ourColor = aColor;
    //ourColor = animatedColor;
    UV = aUV;
    gl_Position = vec4(animatedPos, 1.0);
}