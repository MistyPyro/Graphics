#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform vec2 resolution;
uniform float pixelSize = 8.0;
uniform bool colorReduction = true;
uniform float colorLevels = 8.0;

vec3 quantizeColor(vec3 color, float levels) {
    return floor(color * levels) / levels;
}

void main()
{
    // Calculate pixel block size
    vec2 pixelBlock = vec2(pixelSize) / resolution;
    
    // Snap to pixel grid
    vec2 pixelatedUV = floor(TexCoords / pixelBlock) * pixelBlock;
    
    // Add half pixel offset to sample from center
    pixelatedUV += pixelBlock * 0.5;
    
    // Sample the texture
    vec3 color = texture(screenTexture, pixelatedUV).rgb;
    
    // Optional color reduction for more retro look
    if(colorReduction) {
        color = quantizeColor(color, colorLevels);
    }
    
    //Add slight grid lines for pixel boundaries
    vec2 pixelPos = fract(TexCoords / pixelBlock);
    float grid = 0.0;
    if(pixelPos.x < 0.05 || pixelPos.y < 0.05) {
        grid = 0.1;
    }
    color *= (1.0 - grid);
    
    FragColor = vec4(color, 1.0);
}
