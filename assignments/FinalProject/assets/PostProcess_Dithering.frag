#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform vec2 resolution;
uniform float ditherScale;
uniform bool ordered;

// Bayer matrix for ordered dithering
float bayerMatrix[64] = float[](
    0, 32, 8, 40, 2, 34, 10, 42,
    48, 16, 56, 24, 50, 18, 58, 26,
    12, 44, 4, 36, 14, 46, 6, 38,
    60, 28, 52, 20, 62, 30, 54, 22,
    3, 35, 11, 43, 1, 33, 9, 41,
    51, 19, 59, 27, 49, 17, 57, 25,
    15, 47, 7, 39, 13, 45, 5, 37,
    63, 31, 55, 23, 61, 29, 53, 21
);

float random(vec2 co) {
    return fract(sin(dot(co.xy, vec2(12.9898, 78.233))) * 43758.5453);
}

void main() {
    vec3 color = texture(screenTexture, TexCoords).rgb;
    
    float dither;
    if (ordered) {
        ivec2 pos = ivec2(mod(TexCoords * resolution, 8.0));
        dither = bayerMatrix[pos.y * 8 + pos.x] / 64.0;
    } else {
        dither = random(TexCoords * resolution);
    }
    
    dither = (dither - 0.5) * ditherScale;
    color += dither / 255.0;
    
    FragColor = vec4(color, 1.0);
}