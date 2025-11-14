#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform vec2 resolution;
uniform int brushRadius = 3;
uniform float colorLevels = 8.0;
uniform float edgeStrength = 0.5;

// Kuwahara filter for oil painting effect
vec4 kuwaharaFilter(vec2 uv) {
    vec2 texelSize = 1.0 / resolution;
    int radius = brushRadius;
    
    // Define 4 quadrants
    vec3 means[4];
    vec3 stdDevs[4];
    
    for(int k = 0; k < 4; k++) {
        means[k] = vec3(0.0);
        stdDevs[k] = vec3(0.0);
    }
    
    // Calculate mean and variance for each quadrant
    int samples[4] = int[4](0, 0, 0, 0);
    
    for(int x = -radius; x <= radius; x++) {
        for(int y = -radius; y <= radius; y++) {
            vec2 offset = vec2(float(x), float(y)) * texelSize;
            vec3 color = texture(screenTexture, uv + offset).rgb;
            
            // Determine which quadrant this sample belongs to
            int quadrant = 0;
            if(x >= 0 && y >= 0) quadrant = 0;
            else if(x < 0 && y >= 0) quadrant = 1;
            else if(x < 0 && y < 0) quadrant = 2;
            else quadrant = 3;
            
            means[quadrant] += color;
            stdDevs[quadrant] += color * color;
            samples[quadrant]++;
        }
    }
    
    // Find quadrant with minimum variance
    float minVariance = 1000.0;
    vec3 result = vec3(0.0);
    
    for(int k = 0; k < 4; k++) {
        if(samples[k] > 0) {
            means[k] /= float(samples[k]);
            stdDevs[k] = sqrt(abs(stdDevs[k] / float(samples[k]) - means[k] * means[k]));
            float variance = length(stdDevs[k]);
            
            if(variance < minVariance) {
                minVariance = variance;
                result = means[k];
            }
        }
    }
    
    return vec4(result, 1.0);
}

// Color quantization
vec3 quantizeColor(vec3 color, float levels) {
    return floor(color * levels + 0.5) / levels;
}

void main()
{
    // Apply Kuwahara filter for painterly effect
    vec4 paintColor = kuwaharaFilter(TexCoords);
    
    // Quantize colors for more distinct paint strokes
    paintColor.rgb = quantizeColor(paintColor.rgb, colorLevels);
    
    // Edge detection for brush stroke emphasis
    vec2 texelSize = 1.0 / resolution;
    vec3 edge = vec3(0.0);
    
    for(int x = -1; x <= 1; x++) {
        for(int y = -1; y <= 1; y++) {
            vec2 offset = vec2(float(x), float(y)) * texelSize;
            edge += texture(screenTexture, TexCoords + offset).rgb;
        }
    }
    edge = abs(edge / 9.0 - paintColor.rgb);
    float edgeFactor = length(edge);
    
    // Darken edges slightly for paint stroke effect
    paintColor.rgb = mix(paintColor.rgb, paintColor.rgb * 0.7, edgeFactor * edgeStrength);
    
    // Add slight canvas texture
    float canvasNoise = fract(sin(dot(TexCoords * resolution, vec2(12.9898, 78.233))) * 43758.5453);
    paintColor.rgb += (canvasNoise - 0.5) * 0.02;
    
    FragColor = paintColor;
}
