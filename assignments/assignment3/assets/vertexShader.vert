#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 2) in vec2 aTexCoord;
layout (location = 1) in vec4 aColor;
layout (location = 3) in vec2 aUV;

out vec4 ourColor;
out vec2 uv;
out vec2 TexCoord;

uniform float uTime;
uniform bool isBackground;
uniform float uCharacterScale;
uniform float uAnimationSpeed;
uniform float uTileScale;

void main()
{
    vec3 pos = aPos;
    
    if(isBackground)
    {
    //for the background
    gl_Position = vec4(pos, 1.0);
    TexCoord = aTexCoord * uTileScale;
    }
    else 
    {
    pos *= uCharacterScale;
    
    pos.x += sin(uTime * uAnimationSpeed) * 0.3;
    pos.y += cos(uTime * uAnimationSpeed * 0.7) * 0.095;

    float angle = sin(uTime * uAnimationSpeed * 0.5) * 0.1;
    float cosA = cos(angle);
    float sinA = sin(angle);
        
    float newX = pos.x * cosA - pos.y * sinA;
    float newY = pos.x * sinA + pos.y * cosA;
    pos.x = newX;
    pos.y = newY;

    gl_Position = vec4(pos, 1.0);
    //ourColor = aColor;
  
   // uv = aUV;
   // gl_Position = vec4(aPos, 1.0);
    TexCoord = aTexCoord;
    }

    ourColor = aColor; 
}