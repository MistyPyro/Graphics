#version 330 core
layout (location = 0) in vec3 aPos; // position coordinate 
layout (location = 2) in vec2 aTexCoord; // texture coordinates 
layout (location = 1) in vec4 aColor; // vertex color

out vec4 ourColor; // pass color to fragment shader 
out vec2 TexCoord; // pass texture coordinate 

uniform float uTime; // time for animation 
uniform float uCharacterScale; // scale factor of the character sprite 
uniform float uAnimationSpeed; // speed controller/factor for the animation

void main()
{
vec3 pos = aPos; //creates a vec3 of pos so that it can hold a copy of postion(aPos) so that it can be modifyed 
    
 
    //the character texture rendering and animaion+ scaling 
    pos *= uCharacterScale; //sets the scale/size of the charater by setting pos = to itself times uCharacterScale 
    
    //sets the aniamtion if it bobbing 
    pos.x += sin(uTime * uAnimationSpeed) * 0.3; //it makes it sway horizontaly by seting pos.x to be = to itself + sin of (uTime * uAnimationSpeed) times 0.3
    pos.y += cos(uTime * uAnimationSpeed * 0.7) * 0.095; //it makes it bob vertically by setting pos.y to be itself + cos(uTime * uAnimationSpeed *0.7) * 0.095

    //adds a little of a roataion animation 
    float angle = sin(uTime * uAnimationSpeed * 0.5) * 0.1; //it sets the angle of roation to be sin (uTime * uAnimationSpeed * 0.5) *0.1 
    float cosA = cos(angle); //sets cosA to be cos(angle)
    float sinA = sin(angle); //sets sinA to be sin(angle)
     
    //sets the 2D roations tranfomation 
    float newX = pos.x * cosA - pos.y * sinA; //it sets newX = pos.x * cosA - pos.y * sinA
    float newY = pos.x * sinA + pos.y * cosA; //it sets newY = pos.x * sinA + pos.y * cosA
    pos.x = newX; //sets pos.x to be the newX
    pos.y = newY; //sets pos.y to be the newY

    gl_Position = vec4(pos, 1.0); //sets gl_postion to be the value of the vec4 at pos and 1 
    
    TexCoord = aTexCoord;// Use original texture coordinates

    ourColor = aColor;  // Pass vertex color to fragment shader
}