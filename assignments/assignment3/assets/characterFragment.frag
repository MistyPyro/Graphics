#version 330 core
out vec4 FragColor;
in vec4 ourColor;
in vec2 TexCoord;

uniform sampler2D characterTexture; // samples the characterTexture

void main()
{
 vec4 charColor = texture(characterTexture, TexCoord); //sets a vex4 of charcolor to be the value of texture with the values of characterTexture and TexCoord passed in 
  
     charColor.a *= 0.9; // Make the charactersprite texture semi-transparent by taking its .a/alpha chanle and setting it to be = to itself times 0.9
    // charColor *= ourColor; //sets the charColor to be the value of iteslf time ourcolor       
     FragColor = charColor; //sets fragColor to be the value of charColor 
}