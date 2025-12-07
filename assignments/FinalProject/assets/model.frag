#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

// Textures
uniform sampler2D texture_diffuse1;
uniform sampler2D texture_specular1;

// Lighting
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;

uniform float ambientStrength;
uniform float diffuseStrength;
uniform float specularStrength;
uniform float shininess;
uniform bool blinn;

//Fog uniforms (exponential fog for distance-based visibility)
uniform bool useFog;
uniform vec3 fogColor;
uniform float fogStart;
uniform float fogEnd;
uniform float fogDensity;
uniform int fogType;

void main()
{
    //it gets the texture colors
    vec3 albedo = texture(texture_diffuse1, TexCoords).rgb;
    
    //it calculates ambient lighting
    vec3 ambient = ambientStrength * lightColor;
    
    //it calculates diffuse lighting
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diffuseStrength * diff * lightColor;
    
    //it calculates specular lighting
    vec3 viewDir = normalize(viewPos - FragPos);
    float spec = 0.0;
    
    if (blinn) {
        vec3 halfwayDir = normalize(lightDir + viewDir);
        spec = pow(max(dot(norm, halfwayDir), 0.0), shininess);
    } else {
        vec3 reflectDir = reflect(-lightDir, norm);
        spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    }
    
    vec3 specular = specularStrength * spec * lightColor;
    
    //it combines lighting with albedo
    vec3 result = (ambient + diffuse + specular) * albedo;
    
    //NEW: Apply fog (exponential fog hides distant models)
    if (useFog) {
        float distance = length(viewPos - FragPos);
        float fogFactor;
        
        if (fogType == 0) {
            //it is linear fog
            fogFactor = clamp((fogEnd - distance) / (fogEnd - fogStart), 0.0, 1.0);
        }
        else if (fogType == 1) {
            //it is exponential fog
            fogFactor = exp(-fogDensity * distance);
            fogFactor = clamp(fogFactor, 0.0, 1.0);
        }
        else {
            //it is exponential squared fog (best for hiding distant cars/models)
            fogFactor = exp(-pow(fogDensity * distance, 2.0));
            fogFactor = clamp(fogFactor, 0.0, 1.0);
        }
        
        //it mixes fog color with model color
        result = mix(fogColor, result, fogFactor);
    }
    
    FragColor = vec4(result, 1.0);
}

/*#version 330 core
out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoords;

uniform vec3 lightColor;
uniform float ambientStrength, diffuseStrength, specularStrength, shininess;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform bool blinn;

uniform sampler2D texture_diffuse1;

void main()
{    

        //ambient
        vec3 ambient = ambientStrength * lightColor;

        //diffuse
        vec3 norm = normalize(Normal);
        vec3 lightDir = normalize(lightPos - FragPos);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 diffuse = diffuseStrength * diff * lightColor;

        //Specular
        vec3 viewDir = normalize(viewPos - FragPos);
        float spec;
        //Blinn-Phong lighting
        if (blinn)
        {
            vec3 halfwayDir = normalize(lightDir + viewDir);
            spec = pow(max(dot(norm, halfwayDir), 0.0), shininess);
        }
        else
        {
            vec3 reflectDir = reflect(-lightDir, norm);
            spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
        }
    
        vec3 specular = specularStrength * spec * lightColor;

        vec3 result = (ambient + diffuse + specular) * texture(texture_diffuse1, TexCoords).rgb;

        FragColor = vec4(result, 1.0);
        //FragColor = texture(texture_diffuse1, TexCoords);
}*/