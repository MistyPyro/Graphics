#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform vec2 resolution;
uniform float blurStrength;
uniform vec2 blurDirection;

void main() {
    vec3 color = vec3(0.0);
    const int samples = 16;
    
    vec2 normalizedDirection = normalize(blurDirection) / resolution;
    
    for (int i = 0; i < samples; i++) {
        float t = float(i) / float(samples - 1);
        vec2 offset = normalizedDirection * (t - 0.5) * blurStrength * 0.1;
        color += texture(screenTexture, TexCoords + offset).rgb;
    }
    
    color /= float(samples);
    FragColor = vec4(color, 1.0);
}