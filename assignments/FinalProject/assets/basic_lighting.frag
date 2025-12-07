#version 330 core
out vec4 FragColor; //the output for the fragColor 
in VS_OUT //the inputs from the vertex shader 
{
    vec3 FragPos; //the fragment postoin in the world space 
    vec3 Normal; //the normal vector of the fragment 
    vec2 TexCoords; //the texture cordinates 
} fs_in;

uniform bool renderAsPoints; //a bool that when true lets the object be rendered as points 
uniform float pointSie; //lets/gives control for the points size
uniform int shadingMode; //lets it change to shading modes 
uniform sampler2D texture1; //the texutre sampler that samples and get the texture 
//materials and redering settings/uniforms 
uniform bool useTexture; //the bool to see if the object uses the texture or not 
uniform vec3 lightPos; //the lights postion in the world space 
uniform vec3 viewPos; //the cameras postion/view in the world spcae 
uniform vec3 lightColor; //the color of the light source 
uniform vec3 objectColor; //the color of the object when it has no texutre 
//the lighing model codtions/edits 
uniform float ambientK; //the ambient relefection value
uniform float diffuseK; //the diffuse relfection value
uniform float specularK; //the specualer reflection value
uniform float shininess; //the shineesnes reflection/shaprness value
//lighitng toggle control
uniform bool blinn; //if ture is uses blinn-phong and if flase is uses phong

//Fog uniforms (supports multiple fog types)
uniform bool useFog;
uniform vec3 fogColor;
uniform float fogStart;  //it is for linear fog
uniform float fogEnd;    //it is for linear fog
uniform float fogDensity; //it is for exponential fog (higher = denser, hides distant objects faster)
uniform int fogType; //it is 0=Linear, 1=Exponential, 2=Exponential²

void main()
{
//it decieds if the it will use the base color or the textures 
    vec3 color;

    if(renderAsPoints) //test if the user wants to render it as poitns and if they do then it does 
    {
      
        vec2 circCoord = 2.0 * gl_PointCoord - 1.0;
        if(dot(circCoord, circCoord) > 1.0)
        discard; // Discard fragments outside of the circle
        
        FragColor = vec4(objectColor, 1.0); 
        return;
    }
      if (shadingMode == 0) {
        // UV mode: RG = UV, B = 0
        FragColor = vec4(fs_in.TexCoords.r, fs_in.TexCoords.g, 0.0, 1.0);
        return;
    }
    else if (shadingMode == 1) {
        // Normal mode: RGB = abs(normal)
       // FragColor = vec4(abs(fs_in.Normal), 1.0);
        vec3 normalColor = normalize(fs_in.Normal) * 0.5 + 0.5;
        FragColor = vec4(normalColor, 1.0);
        return;
    }

    if(useTexture) //if use texture is ture then it uses the textures  
    {
    color = texture(texture1, fs_in.TexCoords).rgb; //sets the color to be the texture texture1, fs_in.TexCoords).rgb to use the textures
    }
    else //if use textures is false then it just uses the objectColor/default color that was passed in as a uniform
    {
    color = objectColor;//sets color to be the value of objectColor 
    }

    
    // ambient
    //it simulates the ambinet lighting in the world
    vec3 ambient = ambientK * lightColor; //it sets the vec3 ambient to be the value of the uniform ambientk times lightColor so that 
    //the ambient lighting is the right color and that if the users changes the ambientK value it changes the intecity of the ambient lighting 
   
   // diffuse
   //the lambertian reflection based on surfact ange to the light
    vec3 lightDir = normalize(lightPos - fs_in.FragPos); //it calcualtes the light direction from the fragment to the light 
    //it sets the light direction be be light postion - frag postions 
    vec3 normal = normalize(fs_in.Normal); //it normalizes the surface normal by setting normal to be the normalize value of frag normal 
    float diff = max(dot(lightDir, normal), 0.0); //it gets the cosine of the ange and is clamped to positve and it sets diff to that by
    //getting the max of dot of light dirfection and normal and also 0
    vec3 diffuse = diffuseK * diff * lightColor; //it sets the diffuse to the diffuseK time diff times lightColor so that the light and its 
    //reflection is the right color and also changes based on what the user sets the diffuse and light color to be 
   
   // specular
   //adds shiny highlihgts based on the viewing angle
    vec3 viewDir = normalize(viewPos - fs_in.FragPos); //gets and sets the view direction from the fragment to the camera and it does that 
    //by setting view direction to the normilzed vlaue of view postion - frag postion 
    float spec = 0.0;

    vec3 reflectDir = reflect(-lightDir, normal); //sets the reflection direction to the reflect of -light direction and normal
   
   //test if blinn is true and if it is then it uses blinn-Phong
    if(blinn)
    {
        vec3 halfwayDir = normalize(lightDir + viewDir);// it gets the halfway between the light and the view and it does that by
        //setting halfway direction to the normalized value of light direction plus the view direction
        spec = pow(max(dot(normal, halfwayDir), 0.0), shininess); //sets the spec to be the pow of the max of the dot of normal and halfwaydirection
        //with the max also of 0 and the pow of the shininess do that when the user changes the shininess the spec changes to reflect that 
    }
    else//if blinn is flase then it use standard Phong 
    {
        vec3 reflectDir = reflect(-lightDir, normal); //it reflects light around normal and it sets reflect direction to be the reflect of 
        //-light direction and normal 
        spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess); //it sets spec to be the pow of the max of the dot of view direction and reflect 
        //direction and the max with 0.0 and the power with shininess so that when the user changes the shininess it changes with that 
    }
    vec3 specular = specularK * spec * lightColor;  //sets the specualr to be specularK time spec * lightColor so that the light uses
    //and changes with the specualrk and lighcolor as the user changes them 

    //it comines all the lighing compoents and times it by the surface color 
    vec3 result = (ambient + diffuse + specular) * color; //sets result to be ambient plus diffuse plues specular all times by color 

    //NEW: Apply fog with multiple types (exponential fog hides distant objects)
    if (useFog) {
        float distance = length(viewPos - fs_in.FragPos);
        float fogFactor;
        
        if (fogType == 0) {
            //it is linear fog (simple fade between start and end)
            fogFactor = clamp((fogEnd - distance) / (fogEnd - fogStart), 0.0, 1.0);
        }
        else if (fogType == 1) {
            //it is exponential fog (realistic, objects fade naturally with distance)
            fogFactor = exp(-fogDensity * distance);
            fogFactor = clamp(fogFactor, 0.0, 1.0);
        }
        else {
            //it is exponential squared fog (most realistic, hides distant objects very effectively)
            //This is BEST for hiding distant buildings - they disappear smoothly
            fogFactor = exp(-pow(fogDensity * distance, 2.0));
            fogFactor = clamp(fogFactor, 0.0, 1.0);
        }
        
        //it mixes between fog color and scene color (fogFactor=0 means full fog, fogFactor=1 means no fog)
        result = mix(fogColor, result, fogFactor);
    }

    FragColor = vec4(result, 1.0);//ouputs the light will full opacity 
}

/*#version 330 core
out vec4 FragColor; //the output for the fragColor 
in VS_OUT //the inputs from the vertex shader 
{
    vec3 FragPos; //the fragment postoin in the world space 
    vec3 Normal; //the normal vector of the fragment 
    vec2 TexCoords; //the texture cordinates 
} fs_in;

uniform bool renderAsPoints; //a bool that when true lets the object be rendered as points 
uniform float pointSie; //lets/gives control for the points size
uniform int shadingMode; //lets it change to shading modes 
uniform sampler2D texture1; //the texutre sampler that samples and get the texture 
//materials and redering settings/uniforms 
uniform bool useTexture; //the bool to see if the object uses the texture or not 
uniform vec3 lightPos; //the lights postion in the world space 
uniform vec3 viewPos; //the cameras postion/view in the world spcae 
uniform vec3 lightColor; //the color of the light source 
uniform vec3 objectColor; //the color of the object when it has no texutre 
//the lighing model codtions/edits 
uniform float ambientK; //the ambient relefection value
uniform float diffuseK; //the diffuse relfection value
uniform float specularK; //the specualer reflection value
uniform float shininess; //the shineesnes reflection/shaprness value
//lighitng toggle control
uniform bool blinn; //if ture is uses blinn-phong and if flase is uses phong

//Fog uniforms
uniform bool useFog;
uniform vec3 fogColor;
uniform float fogStart;  // Distance where fog starts
uniform float fogEnd;    // Distance where fog is fully dense
uniform float fogDensity; // For exponential fog

void main()
{
//it decieds if the it will use the base color or the textures 
    vec3 color;

    if(renderAsPoints) //test if the user wants to render it as poitns and if they do then it does 
    {
      
        vec2 circCoord = 2.0 * gl_PointCoord - 1.0;
        if(dot(circCoord, circCoord) > 1.0)
        discard; // Discard fragments outside of the circle
        
        FragColor = vec4(objectColor, 1.0); 
        return;
    }
      if (shadingMode == 0) {
        // UV mode: RG = UV, B = 0
        FragColor = vec4(fs_in.TexCoords.r, fs_in.TexCoords.g, 0.0, 1.0);
        return;
    }
    else if (shadingMode == 1) {
        // Normal mode: RGB = abs(normal)
       // FragColor = vec4(abs(fs_in.Normal), 1.0);
        vec3 normalColor = normalize(fs_in.Normal) * 0.5 + 0.5;
        FragColor = vec4(normalColor, 1.0);
        return;
    }

    if(useTexture) //if use texture is ture then it uses the textures  
    {
    color = texture(texture1, fs_in.TexCoords).rgb; //sets the color to be the texture texture1, fs_in.TexCoords).rgb to use the textures
    }
    else //if use textures is false then it just uses the objectColor/default color that was passed in as a uniform
    {
    color = objectColor;//sets color to be the value of objectColor 
    }

    
    // ambient
    //it simulates the ambinet lighting in the world
    vec3 ambient = ambientK * lightColor; //it sets the vec3 ambient to be the value of the uniform ambientk times lightColor so that 
    //the ambient lighting is the right color and that if the users changes the ambientK value it changes the intecity of the ambient lighting 
   
   // diffuse
   //the lambertian reflection based on surfact ange to the light
    vec3 lightDir = normalize(lightPos - fs_in.FragPos); //it calcualtes the light direction from the fragment to the light 
    //it sets the light direction be be light postion - frag postions 
    vec3 normal = normalize(fs_in.Normal); //it normalizes the surface normal by setting normal to be the normalize value of frag normal 
    float diff = max(dot(lightDir, normal), 0.0); //it gets the cosine of the ange and is clamped to positve and it sets diff to that by
    //getting the max of dot of light dirfection and normal and also 0
    vec3 diffuse = diffuseK * diff * lightColor; //it sets the diffuse to the diffuseK time diff times lightColor so that the light and its 
    //reflection is the right color and also changes based on what the user sets the diffuse and light color to be 
   
   // specular
   //adds shiny highlihgts based on the viewing angle
    vec3 viewDir = normalize(viewPos - fs_in.FragPos); //gets and sets the view direction from the fragment to the camera and it does that 
    //by setting view direction to the normilzed vlaue of view postion - frag postion 
    float spec = 0.0;

    vec3 reflectDir = reflect(-lightDir, normal); //sets the reflection direction to the reflect of -light direction and normal
   
   //test if blinn is true and if it is then it uses blinn-Phong
    if(blinn)
    {
        vec3 halfwayDir = normalize(lightDir + viewDir);// it gets the halfway between the light and the view and it does that by
        //setting halfway direction to the normalized value of light direction plus the view direction
        spec = pow(max(dot(normal, halfwayDir), 0.0), shininess); //sets the spec to be the pow of the max of the dot of normal and halfwaydirection
        //with the max also of 0 and the pow of the shininess do that when the user changes the shininess the spec changes to reflect that 
    }
    else//if blinn is flase then it use standard Phong 
    {
        vec3 reflectDir = reflect(-lightDir, normal); //it reflects light around normal and it sets reflect direction to be the reflect of 
        //-light direction and normal 
        spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess); //it sets spec to be the pow of the max of the dot of view direction and reflect 
        //direction and the max with 0.0 and the power with shininess so that when the user changes the shininess it changes with that 
    }
    vec3 specular = specularK * spec * lightColor;  //sets the specualr to be specularK time spec * lightColor so that the light uses
    //and changes with the specualrk and lighcolor as the user changes them 

    //it comines all the lighing compoents and times it by the surface color 
    vec3 result = (ambient + diffuse + specular) * color; //sets result to be ambient plus diffuse plues specular all times by color 

      if (useFog) {
        float distance = length(viewPos - fs_in.FragPos);
        
        // Linear fog calculation
        float fogFactor = clamp((fogEnd - distance) / (fogEnd - fogStart), 0.0, 1.0);
        
        // Mix between fog color and scene color
        result = mix(fogColor, result, fogFactor);
    }


    FragColor = vec4(result, 1.0);//ouputs the light will full opacity 
}*/

