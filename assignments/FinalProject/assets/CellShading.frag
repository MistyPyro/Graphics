#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPos;

uniform float ambientK;
uniform float diffuseK;
uniform float specularK;
uniform float shininess;

// Cel shading parameters
uniform int celLevels;        //it is the number of shading bands 
uniform float celThreshold;   //the sharpness of bands
uniform bool useOutline;      //it lets it be enable/disable outline
uniform float outlineThickness;

void main()
{
    //it is the ambient use the uniform
    vec3 ambient = ambientK * lightColor;
    
    //it is the code of the diffuse of the cell shaded
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    
    //it isthe diffuse value into the discrete bands
    float celDiff = floor(diff * float(celLevels)) / float(celLevels);
    vec3 diffuse = celDiff * diffuseK * lightColor;
    
    //it is the specular of the cell shaded
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    
    //it is the specular for the cartoon highlight
    float celSpec = step(0.5, spec);
    vec3 specular = celSpec * specularK * lightColor;
    
    //it adds the lighting together 
    vec3 result = (ambient + diffuse + specular) * objectColor;
    
    //it is the edge detection for outline
    float edge = max(0.0, dot(norm, viewDir));
    if (useOutline && edge < outlineThickness) {
        result = vec3(0.0); //is is for the black outline
    }
    
    FragColor = vec4(result, 1.0);
}