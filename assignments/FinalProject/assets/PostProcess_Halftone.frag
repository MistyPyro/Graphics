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
uniform float intensity;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform vec2 resolution;

void main()
{    
    // Normalized pixel coordinates (from 0 to 1)
    vec2 uv = TexCoords * resolution;

    vec3 color = texture(screenTexture, TexCoords).rgb;
    // Convert to grayscale luminance
    float gray = dot(color, vec3(1.0, 1.0, 1.0));
    
    // Create a grid pattern
    vec2 coord = uv * dotScale;
    vec2 cell = fract(coord);
    
    // Distance from cell center
    float dist = length(cell - vec2(0.5));
    
    // Dot radius based on brightness
    float radius = (1.5 - gray) * 0.35;
    
    // make it into circles
    float mask = step(radius, dist);
    
    //apply to color
    vec3 finalColor = color * mask;
    
    FragColor = vec4(mix(color, finalColor, intensity), 1.0);
}
