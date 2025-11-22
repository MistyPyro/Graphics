#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform float blurStrength;
uniform vec2 center;
uniform int samples;

void main() {
    vec3 color = vec3(0.0);
    vec2 direction = TexCoords - center;
    
    for (int i = 0; i < samples; i++) {
        float scale = 1.0 - blurStrength * (float(i) / float(samples - 1));
        color += texture(screenTexture, center + direction * scale).rgb;
    }
    
    color /= float(samples);
    FragColor = vec4(color, 1.0);
}