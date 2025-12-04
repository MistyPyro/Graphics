#version 330 core
out vec4 FragColor;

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

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform vec2 resolution;

void main()
{
    // Calculate basic Phong lighting
    //vec3 norm = normalize(Normal);
    //vec3 lightDir = normalize(lightPos - FragPos);
    //vec3 viewDir = normalize(viewPos - FragPos);
    
    // Ambient
    //vec3 ambient = ambientK * lightColor;
    
    // Diffuse
    //float diff = max(dot(norm, lightDir), 0.0);
    //vec3 diffuse = diffuseK * diff * lightColor;
    
    // Specular
    //vec3 reflectDir = reflect(-lightDir, norm);
    //float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    //vec3 specular = specularK * spec * lightColor;
    
    // Calculate total lighting intensity
    //float intensity = (ambient.r + diffuse.r + specular.r) / 3.0;
        
    // Standard Phong shading
    //vec3 result = (ambient + diffuse + specular) * objectColor;
    //FragColor = vec4(result, 1.0);
    
    // Normalized pixel coordinates (from 0 to 1)
    vec2 uv = TexCoords * resolution;

    vec3 color = texture(screenTexture, TexCoords).rgb;
    // Convert to grayscale luminance
    float gray = dot(color, vec3(1.0, 1.0, 1.0));
    
    // Create a grid pattern
    vec2 coord = uv * dotScale;
    vec2 cell = fract(coord);
    
    // Distance from cell center
    float dist = length(cell);
    
    // Dot radius based on brightness
    float radius = (1.5 - gray) * 0.8;
    
    // If outside radius, make it white
    float mask = step(radius, dist);
    
    vec3 finalColor = color * mask;
    
    FragColor = vec4(finalColor, 1.0);

    //FragColor = vec4(finalColor, 1.0);


}
