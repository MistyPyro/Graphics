#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform vec2 resolution;
uniform float charSize;
uniform bool useColor;

float character(int n, vec2 p) {
    p = floor(p * vec2(4.0, -4.0) + 2.5);
    if (clamp(p.x, 0.0, 4.0) == p.x && clamp(p.y, 0.0, 4.0) == p.y) {
        int a = int(floor(p.x) + 5.0 * floor(p.y));
        if (((n >> a) & 1) == 1) return 1.0;
    }
    return 0.0;
}

void main() {
    vec2 uv = TexCoords * resolution / charSize;
    vec2 block = floor(uv);
    vec2 uv_block = fract(uv);
    
    vec2 sampleUV = (block * charSize + charSize * 0.5) / resolution;
    vec3 col = texture(screenTexture, sampleUV).rgb;
    float gray = dot(col, vec3(0.299, 0.587, 0.114));
    
    // ASCII character set based on brightness
    int charIndex;
    if (gray < 0.2) charIndex = 0;
    else if (gray < 0.4) charIndex = 46; // .
    else if (gray < 0.6) charIndex = 42; // *
    else if (gray < 0.8) charIndex = 35; // #
    else charIndex = 64; // @
    
    float char_val = character(charIndex == 0 ? 0 : 
                               charIndex == 46 ? 2048 :
                               charIndex == 42 ? 5130 :
                               charIndex == 35 ? 23350 : 31727, uv_block);
    
    vec3 finalColor = useColor ? col * char_val : vec3(gray * char_val);
    
    FragColor = vec4(finalColor, 1.0);
}