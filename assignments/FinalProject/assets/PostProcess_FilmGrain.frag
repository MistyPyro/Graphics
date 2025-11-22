#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform float time;
uniform float grainIntensity;
uniform float grainScale;

float random(vec2 co) {
    return fract(sin(dot(co.xy, vec2(12.9898, 78.233)) + time) * 43758.5453);
}

void main() {
    vec3 color = texture(screenTexture, TexCoords).rgb;
    
    float grain = random(TexCoords * grainScale) * 2.0 - 1.0;
    color += grain * grainIntensity;
    
    FragColor = vec4(color, 1.0);
}