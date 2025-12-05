#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform vec2 resolution;

// Effect toggles and blend weights
uniform bool useCellShading;
uniform bool useCrosshatch;
uniform bool useHalftone;
uniform float cellShadingWeight;
uniform float crosshatchWeight;
uniform float halftoneWeight;

// Cell Shading parameters
uniform int celLevels;
uniform float celThreshold;
uniform bool useOutline;
uniform float outlineThickness;

// Crosshatch parameters
uniform float hatchScale;
uniform float hatchRotation;

// Halftone parameters
uniform float dotScale;

// ======================== CELL SHADING ========================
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

vec3 applyCellShading(vec3 color) {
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
    vec3 celColor = color * (quantizedLum / max(luminance, 0.001));
    
    // Apply outline if enabled
    if (useOutline) {
        vec2 texelSize = 1.0 / resolution;
        float edge = detectEdge(TexCoords, texelSize);
        celColor = mix(celColor, vec3(0.0), edge);
    }
    
    return celColor;
}

// ======================== CROSSHATCH ========================
float crosshatch(vec2 uv, float luminance) {
    float angle = radians(hatchRotation);
    mat2 rot = mat2(cos(angle), -sin(angle), sin(angle), cos(angle));
    vec2 rotUV = rot * uv * hatchScale;
    
    float pattern = 0.0;
    
    // Multiple hatch layers based on darkness
    if (luminance < 0.9) {
        pattern += abs(sin(rotUV.x * 3.14159));
    }
    if (luminance < 0.7) {
        pattern += abs(sin(rotUV.y * 3.14159));
    }
    if (luminance < 0.5) {
        pattern += abs(sin((rotUV.x - rotUV.y) * 3.14159));
    }
    if (luminance < 0.3) {
        pattern += abs(sin((rotUV.x + rotUV.y) * 3.14159));
    }
    
    return clamp(pattern, 0.0, 1.0);
}

vec3 applyCrosshatch(vec3 color) {
    // Calculate luminance
    float luminance = dot(color, vec3(0.299, 0.587, 0.114));
    
    // Apply crosshatch pattern
    vec2 uv = TexCoords * resolution;
    float hatch = crosshatch(uv, luminance);
    
    // Blend original color with hatch pattern
    return color * (1.0 - hatch * 0.7);
}

// ======================== HALFTONE ========================
vec3 applyHalftone(vec3 color) {
    // Normalized pixel coordinates
    vec2 uv = TexCoords * resolution;
    
    // Convert to grayscale luminance
    float gray = dot(color, vec3(1.0, 1.0, 1.0));
    
    // Create a grid pattern
    vec2 coord = uv * dotScale;
    vec2 cell = fract(coord);
    
    // Distance from cell center (centered at 0.5, 0.5)
    float dist = length(cell - vec2(0.5));
    
    // Dot radius based on brightness (inverted so darker = larger dots)
    float radius = (1.5 - gray) * 0.35;
    
    // If outside radius, make it white
    float mask = step(radius, dist);
    
    return color * mask;
}

// ======================== MAIN ========================
void main()
{
    vec3 color = texture(screenTexture, TexCoords).rgb;
    vec3 finalColor = color;
    
    // Apply each effect based on toggles and blend them
    vec3 cellColor = color;
    vec3 crossColor = color;
    vec3 halfColor = color;
    
    if (useCellShading) {
        cellColor = applyCellShading(color);
    }
    
    if (useCrosshatch) {
        crossColor = applyCrosshatch(color);
    }
    
    if (useHalftone) {
        halfColor = applyHalftone(color);
    }
    
    // Blend the effects together based on weights
    // Start with original color
    finalColor = color;
    
    // Calculate total weight for normalization
    float totalWeight = 0.0;
    if (useCellShading) totalWeight += cellShadingWeight;
    if (useCrosshatch) totalWeight += crosshatchWeight;
    if (useHalftone) totalWeight += halftoneWeight;
    
    // If no effects are enabled, just show original color
    if (totalWeight > 0.0) {
        // Normalize weights
        float normCellWeight = useCellShading ? cellShadingWeight / totalWeight : 0.0;
        float normCrossWeight = useCrosshatch ? crosshatchWeight / totalWeight : 0.0;
        float normHalfWeight = useHalftone ? halftoneWeight / totalWeight : 0.0;
        
        // Blend effects
        finalColor = cellColor * normCellWeight + 
                     crossColor * normCrossWeight + 
                     halfColor * normHalfWeight;
    }
    
    FragColor = vec4(finalColor, 1.0);
}
