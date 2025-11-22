#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform vec2 resolution;
uniform float strength;

void main() {
    vec2 texelSize = 1.0 / resolution;
    
    vec3 center = texture(screenTexture, TexCoords).rgb;
    vec3 top = texture(screenTexture, TexCoords + vec2(0.0, texelSize.y)).rgb;
    vec3 bottom = texture(screenTexture, TexCoords - vec2(0.0, texelSize.y)).rgb;
    vec3 left = texture(screenTexture, TexCoords - vec2(texelSize.x, 0.0)).rgb;
    vec3 right = texture(screenTexture, TexCoords + vec2(texelSize.x, 0.0)).rgb;
    
    vec3 edges = (top + bottom + left + right) * 0.25;
    vec3 sharpened = center + (center - edges) * strength;
    
    FragColor = vec4(sharpened, 1.0);
}