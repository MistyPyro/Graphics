#version 330 core
out vec4 FragColor;
in vec2 TexCoord;
uniform sampler2D screenTexture;
uniform float aberrationStrength; // 0.003 default

void main() {
    vec2 offset = vec2(aberrationStrength, 0.0);
    
    // Sample red, green, blue channels at different positions
    float r = texture(screenTexture, TexCoord + offset).r;
    float g = texture(screenTexture, TexCoord).g;
    float b = texture(screenTexture, TexCoord - offset).b;
    
    FragColor = vec4(r, g, b, 1.0);
}