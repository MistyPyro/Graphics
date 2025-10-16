#version 330 core
layout (location = 0) in vec3 aPos; //the postion coordnate 
layout (location = 1) in vec3 aNormal; //normal uniform
layout (location = 2) in vec2 aTexCoord; //the texture coordnates 
layout (location = 5) in vec4 aColor;//the vertex color
layout (location = 6) in vec2 aUV; //extra UV coords

out vec4 ourColor; //a pass color to the fragment shadder 
out vec2 uv; //pass UV coord
out vec2 TexCoord; //a pass texture coordnate 

uniform float uTime; // the time for the animation 
uniform bool isBackground; //test if the textre is the background or not 
uniform float uCharacterScale; //is the scale factor of the character sprtite 
uniform float uAnimationSpeed; //the speed controler/factor for the animation
uniform float uTileScale; //the scale factor for the tile scale for the background 
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    /*vec3 pos = aPos; //creates a vec3 of pos so that it can hold a copy of postion(aPos) so that it can be modifyed 
    
    if(isBackground)//tests if isbackground is true/if the texture is the background 
    {
    //for the background
    gl_Position = vec4(pos, 1.0); //sets gl_postion to be the value of the vec4 at pos and 1 to have a simple passthrough with texture scaling 
    TexCoord = aTexCoord * uTileScale;//sets texcoord to the value of atexcoord times utilescale which sclaes the texture coords for the tiling 
    }
    else //if it is not the background 
    {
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
    }

    ourColor = aColor;  // Pass vertex color to fragment shader*/
    gl_Position = projection * view * model * vec4(aPos, 1.0); 
    TexCoord = aTexCoord; //pass the textyre coodnates to the gragment shader
}