#version 330 core
layout (location = 0) in vec3 aPos; // the vertex postion in the model space 
layout (location = 1) in vec3 aNormal; // the vertex normal in the model space 
layout (location = 2) in vec2 aTexCoords; //the texture cordinates 

out VS_OUT {
    vec3 FragPos; //fragmetn postion in the world space 
    vec3 Normal; //the normal vector in the world space 
    vec2 TexCoords; //the texture cordniates
} vs_out;

uniform mat4 model; //the model matrix for transforms in the model to world space 
uniform mat4 projection; //the projection mattix with the prespective projection
uniform mat4 view;// the view matrix with the transforms from world space to camera/view
uniform mat3 normalMatrix; //adds a normal matrix 


void main()
{
//transforms vertex postions to world space 
    vs_out.FragPos = vec3(model * vec4(aPos, 1.0)); //sets frag postion to be the vec3 of model time a vec4 of a postion and 1

//transforms normal to world space it also makes sure that the normlas remain perpendiculaer to surfaces after non uniform scaling 
   // vs_out.Normal = mat3(transpose(inverse(model))) * aNormal;//it sets the out normal to be the value of mat3 transposed the invers of model
    //all times aNormal 
       vs_out.Normal = normalMatrix * aNormal;
      //vs_out.Normal = aNormal;
   
    //passes the texture cordinates through unchaged 
    vs_out.TexCoords = aTexCoords; //it sets the out texture cordinates to be the value of aTexCoords
    
    //it caculates the final vertex postion in the clip space 
   // gl_Position = projection * view * vec4(vs_out.FragPos, 1.0); //it sets gl_postion to be projection times view times the vec4 of frag postion and 1
   //   gl_Position = projection * view * model * vec4(aPos, 1.0); //it sets gl_postion to be projection times view times model time the vec4 of aPos and 1
   gl_Position = projection * view * model * vec4(aPos, 1.0);
  
}