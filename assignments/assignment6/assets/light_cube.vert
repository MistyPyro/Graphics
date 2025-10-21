#version 330 core
layout (location = 0) in vec3 aPos; //the postion cordinate
layout (location = 1) in vec3 aNormal; //the normal 
layout (location = 2) in vec2 aTexCoords; //the texture cordinates 

out vec3 FragPos; //passes frag postion to the fragment shader 
out vec3 Normal; //passes the normal to the framgment shader 
out vec2 TexCoords; //passes the texture cordinates to the fragment shader

uniform mat4 model; //the model uniform for the modeling 
uniform mat4 view; // the view unimfrom for the view
uniform mat4 projection; //the projection uniforms for the projection  

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0)); //it sets the fragPos to be a vec3 that is model times a vec4 of aPos and 1 
    Normal = mat3(transpose(inverse(model))) * aNormal; //it sets the normal to be a mat3 that is the transpose of the inverse of model all times aNormal
    TexCoords = aTexCoords; //it sets TexCoords to the value of aTexCoords 
    
  gl_Position = projection * view * vec4(FragPos, 1.0); //it sets the gl potion to be projection times view times a vec4 of fragPos and 1
}