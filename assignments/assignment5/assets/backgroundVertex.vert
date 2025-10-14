#version 330 core
layout (location = 0) in vec3 aPos; // position coordinate 
layout (location = 2) in vec2 aTexCoord; // texture coordinates 
layout (location = 1) in vec4 aColor; // vertex color

out vec4 ourColor; // pass color to fragment shader 
out vec2 TexCoord; // pass texture coordinate 

uniform float uTileScale; // scale factor for tile scale for background 

void main()
{
    // For background - simple passthrough with texture scaling
    gl_Position = vec4(aPos, 1.0);
    
    // Scale texture coords for tiling effect bu stting TexCoord to be the value of atexcoord times utileScale 
    TexCoord = aTexCoord * uTileScale;
    
    //it Passes vertex color to fragment shader
    ourColor = aColor;
}