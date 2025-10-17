#version 330 core
out vec4 FragColor;

uniform vec3 lightColor; //sets/is/chages the color of the light 

void main()
{
    FragColor = vec4(lightColor, 1.0); //sets the fragColor to be a vec4 that is just the vec3 uniform of lighColor and 1 to make it match what
    //the lightcolor is if and as it changes 
}