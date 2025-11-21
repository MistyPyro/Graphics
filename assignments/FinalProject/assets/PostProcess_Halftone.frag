#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform vec3 objectColor;

uniform float ambientK;
uniform float diffuseK;
uniform float specularK;
uniform float shininess;

uniform float dotScale;

void main()
{
    // Calculate basic Phong lighting
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    
    // Ambient
    vec3 ambient = ambientK * lightColor;
    
    // Diffuse
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diffuseK * diff * lightColor;
    
    // Specular
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular = specularK * spec * lightColor;
    
    // Calculate total lighting intensity
    float intensity = (ambient.r + diffuse.r + specular.r) / 3.0;
        
    // Standard Phong shading
    //vec3 result = (ambient + diffuse + specular) * objectColor;
    //FragColor = vec4(result, 1.0);
    
    vec2 uv = TexCoords;

    vec2 cellUv = fract(uv * (800 * 600) / dotScale);

    vec3 color = vec3(diffuseK, uv);
    float brightness = (color.x + color.y + color.z) / 3.0;

    float alpha = smoothstep(ambientK, ambientK + 0.1, brightness * ambientK);

    vec3 result = vec3(alpha);
    FragColor = vec4(result, 1.0);

}
