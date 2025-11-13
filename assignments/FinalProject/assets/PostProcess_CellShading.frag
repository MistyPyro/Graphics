#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform int celLevels;
uniform float celThreshold;
uniform bool useOutline;
uniform float outlineThickness;
uniform vec2 resolution;

// Edge detection for outlines
float detectEdge(vec2 uv, vec2 texelSize) {
    float depth = texture(depthTexture, uv).r;
    
    // Sample neighboring depths
    float depthN = texture(depthTexture, uv + vec2(0.0, texelSize.y)).r;
    float depthS = texture(depthTexture, uv - vec2(0.0, texelSize.y)).r;
    float depthE = texture(depthTexture, uv + vec2(texelSize.x, 0.0)).r;
    float depthW = texture(depthTexture, uv - vec2(texelSize.x, 0.0)).r;
    
    // Calculate depth differences
    float depthDiff = abs(depthN - depth) + abs(depthS - depth) + 
                      abs(depthE - depth) + abs(depthW - depth);
    
    return step(outlineThickness, depthDiff);
}

void main()
{
    vec3 color = texture(screenTexture, TexCoords).rgb;
    
    // Calculate luminance
    float luminance = dot(color, vec3(0.299, 0.587, 0.114));
    
    // Quantize to discrete levels
    float levelSize = 1.0 / float(celLevels);
    float quantizedLum = floor(luminance / levelSize) * levelSize;
    
    // Add threshold for smoother transitions
    quantizedLum = smoothstep(quantizedLum - celThreshold, 
                              quantizedLum + celThreshold, 
                              luminance) * levelSize + quantizedLum;
    
    // Apply quantized lighting to color
    vec3 celColor = color * (quantizedLum / luminance);
    
    // Apply outline if enabled
    if (useOutline) {
        vec2 texelSize = 1.0 / resolution;
        float edge = detectEdge(TexCoords, texelSize);
        celColor = mix(celColor, vec3(0.0), edge);
    }
    
    FragColor = vec4(celColor, 1.0);
}