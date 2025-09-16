#version 330 core
out vec4 FragColor;
in vec4 ourColor;
in vec2 UV;



void main()
{
FragColor = vec4(UV, 0.0, 1.0);
  // FragColor = vec4(ourColor, 1.0);
}