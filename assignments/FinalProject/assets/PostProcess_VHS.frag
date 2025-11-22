#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform vec2 resolution;
uniform float time;
uniform float glitchIntensity;
uniform float colorOffset;
uniform float noiseIntensity;

float random(vec2 co) {
    return fract(sin(dot(co.xy, vec2(12.9898, 78.233)) + time) * 43758.5453);
}

void main() {
    vec2 uv = TexCoords;
    
    // Random glitch effect
    float glitch = step(0.98, random(vec2(time, uv.y)));
    uv.x += (random(vec2(time, uv.y)) - 0.5) * glitchIntensity * glitch;
    
    // Chromatic aberration
    float r = texture(screenTexture, uv + vec2(colorOffset, 0.0)).r;
    float g = texture(screenTexture, uv).g;
    float b = texture(screenTexture, uv - vec2(colorOffset, 0.0)).b;
    
    vec3 color = vec3(r, g, b);
    
    // Static noise
    float noise = random(uv) * noiseIntensity;
    color += noise;
    
    // Tracking lines
    float line = step(0.99, random(vec2(time * 2.0, floor(uv.y * 100.0))));
    color *= 1.0 - line * 0.5;
    
    FragColor = vec4(color, 1.0);
}