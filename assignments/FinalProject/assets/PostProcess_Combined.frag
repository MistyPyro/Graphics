#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform vec2 resolution;
uniform float time;

// ========== BASE COMBINED EFFECTS ==========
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

// ========== LAYERED EFFECTS TOGGLES ==========
uniform bool layerFilmGrain;
uniform bool layerDithering;
uniform bool layerPixelation;
uniform bool layerSharpen;
uniform bool layerSketch;
uniform bool layerOilPaint;
uniform bool layerWatercolor;
uniform bool layerRadialBlur;
uniform bool layerVHS;

// ========== LAYERED EFFECTS PARAMETERS ==========
// Film Grain
uniform float grainIntensity;
uniform float grainScale;

// Dithering
uniform float ditherScale;
uniform bool ordered;

// Pixelation
uniform float pixelSize;
uniform bool colorReduction;
uniform float colorLevels;

// Sharpen
uniform float sharpenStrength;

// Sketch
uniform float sketchDensity;
uniform float sketchIntensity;
uniform float paperTexture;

// Oil Paint
uniform int brushRadius;
uniform float oilColorLevels;
uniform float oilEdgeStrength;

// Watercolor
uniform float bleedAmount;
uniform float edgeDarkening;
uniform float paperGrain;
uniform float colorIntensity;

// Radial Blur
uniform float radialBlurStrength;
uniform vec2 radialBlurCenter;
uniform int radialBlurSamples;

// VHS
uniform float vhsGlitchIntensity;
uniform float vhsColorOffset;
uniform float vhsNoiseIntensity;

// ======================== CELL SHADING ========================
float detectEdge(vec2 uv, vec2 texelSize) {
    float depth = texture(depthTexture, uv).r;
    
    float depthN = texture(depthTexture, uv + vec2(0.0, texelSize.y)).r;
    float depthS = texture(depthTexture, uv - vec2(0.0, texelSize.y)).r;
    float depthE = texture(depthTexture, uv + vec2(texelSize.x, 0.0)).r;
    float depthW = texture(depthTexture, uv - vec2(texelSize.x, 0.0)).r;
    
    float depthDiff = abs(depthN - depth) + abs(depthS - depth) + 
                      abs(depthE - depth) + abs(depthW - depth);
    
    return step(outlineThickness, depthDiff);
}

vec3 applyCellShading(vec3 color) {
    float luminance = dot(color, vec3(0.299, 0.587, 0.114));
    
    float levelSize = 1.0 / float(celLevels);
    float quantizedLum = floor(luminance / levelSize) * levelSize;
    
    quantizedLum = smoothstep(quantizedLum - celThreshold, 
                              quantizedLum + celThreshold, 
                              luminance) * levelSize + quantizedLum;
    
    vec3 celColor = color * (quantizedLum / max(luminance, 0.001));
    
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
    float luminance = dot(color, vec3(0.299, 0.587, 0.114));
    vec2 uv = TexCoords * resolution;
    float hatch = crosshatch(uv, luminance);
    return color * (1.0 - hatch * 0.7);
}

// ======================== HALFTONE ========================
vec3 applyHalftone(vec3 color) {
    vec2 uv = TexCoords * resolution;
    float gray = dot(color, vec3(1.0, 1.0, 1.0));
    
    vec2 coord = uv * dotScale;
    vec2 cell = fract(coord);
    float dist = length(cell - vec2(0.5));
    float radius = (1.5 - gray) * 0.35;
    float mask = step(radius, dist);
    
    return color * mask;
}

// ======================== LAYERED EFFECTS ========================

// Film Grain
float random(vec2 co) {
    return fract(sin(dot(co.xy, vec2(12.9898, 78.233)) + time) * 43758.5453);
}

vec3 applyFilmGrain(vec3 color) {
    float grain = random(TexCoords * grainScale) * 2.0 - 1.0;
    return color + grain * grainIntensity;
}

// Dithering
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

vec3 applyDithering(vec3 color) {
    float dither;
    if (ordered) {
        ivec2 pos = ivec2(mod(TexCoords * resolution, 8.0));
        dither = bayerMatrix[pos.y * 8 + pos.x] / 64.0;
    } else {
        dither = random(TexCoords * resolution);
    }
    
    dither = (dither - 0.5) * ditherScale;
    return color + dither / 255.0;
}

// Pixelation
vec3 applyPixelation(vec3 color) {
    vec2 pixelCoord = floor(TexCoords * resolution / pixelSize) * pixelSize;
    vec3 pixelColor = texture(screenTexture, pixelCoord / resolution).rgb;
    
    if (colorReduction) {
        pixelColor = floor(pixelColor * colorLevels) / colorLevels;
    }
    
    return pixelColor;
}

// Sharpen
vec3 applySharpen(vec3 color) {
    vec2 texelSize = 1.0 / resolution;
    
    vec3 n = texture(screenTexture, TexCoords + vec2(0.0, texelSize.y)).rgb;
    vec3 s = texture(screenTexture, TexCoords - vec2(0.0, texelSize.y)).rgb;
    vec3 e = texture(screenTexture, TexCoords + vec2(texelSize.x, 0.0)).rgb;
    vec3 w = texture(screenTexture, TexCoords - vec2(texelSize.x, 0.0)).rgb;
    
    vec3 laplacian = (4.0 * color - n - s - e - w) * sharpenStrength;
    return color + laplacian;
}

// Sketch
float hash(vec2 p) {
    return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}

vec3 applySketch(vec3 color) {
    vec2 texelSize = 1.0 / resolution;
    float luminance = dot(color, vec3(0.299, 0.587, 0.114));
    
    // Edge detection
    float n = dot(texture(screenTexture, TexCoords + vec2(0.0, texelSize.y)).rgb, vec3(0.299, 0.587, 0.114));
    float s = dot(texture(screenTexture, TexCoords - vec2(0.0, texelSize.y)).rgb, vec3(0.299, 0.587, 0.114));
    float e = dot(texture(screenTexture, TexCoords + vec2(texelSize.x, 0.0)).rgb, vec3(0.299, 0.587, 0.114));
    float w = dot(texture(screenTexture, TexCoords - vec2(texelSize.x, 0.0)).rgb, vec3(0.299, 0.587, 0.114));
    
    float edge = abs(n - s) + abs(e - w);
    edge *= sketchIntensity;
    
    // Add paper texture
    float paper = hash(TexCoords * resolution) * paperTexture;
    
    // Sketch lines
    vec2 sketchUV = TexCoords * resolution * sketchDensity;
    float lines = abs(sin(sketchUV.x)) * abs(sin(sketchUV.y));
    
    float sketch = clamp(edge + paper + lines * (1.0 - luminance), 0.0, 1.0);
    vec3 sketchColor = mix(vec3(1.0), vec3(0.0), sketch);
    
    return mix(color, sketchColor, 0.7);
}

// Oil Paint (simplified for performance)
vec3 applyOilPaint(vec3 color) {
    vec2 texelSize = 1.0 / resolution;
    vec3 sumColor = vec3(0.0);
    float sumWeight = 0.0;
    
    int radius = min(brushRadius, 4); // Limit for performance
    
    for (int x = -radius; x <= radius; x++) {
        for (int y = -radius; y <= radius; y++) {
            vec2 offset = vec2(float(x), float(y)) * texelSize;
            vec3 sample = texture(screenTexture, TexCoords + offset).rgb;
            
            // Quantize color
            sample = floor(sample * oilColorLevels) / oilColorLevels;
            
            float weight = 1.0;
            sumColor += sample * weight;
            sumWeight += weight;
        }
    }
    
    return sumColor / sumWeight;
}

// Watercolor
vec3 applyWatercolor(vec3 color) {
    vec2 texelSize = 1.0 / resolution;
    
    // Edge detection for darkening
    vec3 n = texture(screenTexture, TexCoords + vec2(0.0, texelSize.y)).rgb;
    vec3 s = texture(screenTexture, TexCoords - vec2(0.0, texelSize.y)).rgb;
    vec3 e = texture(screenTexture, TexCoords + vec2(texelSize.x, 0.0)).rgb;
    vec3 w = texture(screenTexture, TexCoords - vec2(texelSize.x, 0.0)).rgb;
    
    vec3 edgeAmount = abs(n - color) + abs(s - color) + abs(e - color) + abs(w - color);
    float edge = length(edgeAmount);
    
    // Apply edge darkening
    color *= (1.0 - edge * edgeDarkening);
    
    // Apply color bleeding (simple blur)
    vec3 bleed = (n + s + e + w) * 0.25;
    color = mix(color, bleed, bleedAmount * 0.3);
    
    // Increase color saturation
    color *= colorIntensity;
    
    // Paper grain
    float grain = hash(TexCoords * resolution) * paperGrain;
    color += grain;
    
    return color;
}

// Radial Blur
vec3 applyRadialBlur(vec3 color) {
    vec3 blurred = vec3(0.0);
    vec2 dir = TexCoords - radialBlurCenter;
    
    for (int i = 0; i < radialBlurSamples; i++) {
        float scale = 1.0 - radialBlurStrength * (float(i) / float(radialBlurSamples));
        vec2 offset = dir * (1.0 - scale);
        blurred += texture(screenTexture, TexCoords - offset).rgb;
    }
    
    return blurred / float(radialBlurSamples);
}

// VHS Effect
vec3 applyVHS(vec3 color) {
    vec2 uv = TexCoords;
    
    // Glitch offset
    float glitch = hash(vec2(time * 10.0, floor(uv.y * 50.0))) * vhsGlitchIntensity;
    uv.x += glitch * 0.05;
    
    // Color separation
    vec3 vhsColor;
    vhsColor.r = texture(screenTexture, uv + vec2(vhsColorOffset, 0.0)).r;
    vhsColor.g = texture(screenTexture, uv).g;
    vhsColor.b = texture(screenTexture, uv - vec2(vhsColorOffset, 0.0)).b;
    
    // Add noise
    float noise = hash(uv * time) * vhsNoiseIntensity;
    vhsColor += noise;
    
    return vhsColor;
}

// ======================== MAIN ========================
void main()
{
    vec3 color = texture(screenTexture, TexCoords).rgb;
    vec3 finalColor = color;
    
    // ========== STEP 1: Apply base combined effects ==========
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
    
    // Blend the base effects
    float totalWeight = 0.0;
    if (useCellShading) totalWeight += cellShadingWeight;
    if (useCrosshatch) totalWeight += crosshatchWeight;
    if (useHalftone) totalWeight += halftoneWeight;
    
    if (totalWeight > 0.0) {
        float normCellWeight = useCellShading ? cellShadingWeight / totalWeight : 0.0;
        float normCrossWeight = useCrosshatch ? crosshatchWeight / totalWeight : 0.0;
        float normHalfWeight = useHalftone ? halftoneWeight / totalWeight : 0.0;
        
        finalColor = cellColor * normCellWeight + 
                     crossColor * normCrossWeight + 
                     halfColor * normHalfWeight;
    }
    
    // ========== STEP 2: Layer additional effects on top ==========
    // These are applied sequentially on top of the combined base
    
    if (layerPixelation) {
        finalColor = applyPixelation(finalColor);
    }
    
    if (layerOilPaint) {
        finalColor = applyOilPaint(finalColor);
    }
    
    if (layerWatercolor) {
        finalColor = applyWatercolor(finalColor);
    }
    
    if (layerSketch) {
        finalColor = applySketch(finalColor);
    }
    
    if (layerRadialBlur) {
        finalColor = applyRadialBlur(finalColor);
    }
    
    if (layerSharpen) {
        finalColor = applySharpen(finalColor);
    }
    
    if (layerDithering) {
        finalColor = applyDithering(finalColor);
    }
    
    if (layerFilmGrain) {
        finalColor = applyFilmGrain(finalColor);
    }
    
    if (layerVHS) {
        finalColor = applyVHS(finalColor);
    }
    
    FragColor = vec4(finalColor, 1.0);
}



/*#version 330 core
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
}*/
