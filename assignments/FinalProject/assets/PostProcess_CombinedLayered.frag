#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform vec2 resolution;

// Effect order control (0 = disabled, 1-3 = order of application)
uniform int cellShadingOrder;    // 0 = off, 1-3 = order
uniform int crosshatchOrder;     // 0 = off, 1-3 = order
uniform int halftoneOrder;       // 0 = off, 1-3 = order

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

// Effect intensity multipliers (0.0 - 1.0)
uniform float cellIntensity;
uniform float crossIntensity;
uniform float halfIntensity;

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

vec3 applyCellShading(vec3 color, float intensity) {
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
    
    return mix(color, celColor, intensity);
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

vec3 applyCrosshatch(vec3 color, float intensity) {
    float luminance = dot(color, vec3(0.299, 0.587, 0.114));
    vec2 uv = TexCoords * resolution;
    float hatch = crosshatch(uv, luminance);
    
    vec3 crossColor = color * (1.0 - hatch * 0.7);
    return mix(color, crossColor, intensity);
}

// ======================== HALFTONE ========================
vec3 applyHalftone(vec3 color, float intensity) {
    vec2 uv = TexCoords * resolution;
    float gray = dot(color, vec3(1.0, 1.0, 1.0));
    
    vec2 coord = uv * dotScale;
    vec2 cell = fract(coord);
    float dist = length(cell - vec2(0.5));
    float radius = (1.5 - gray) * 0.35;
    float mask = step(radius, dist);
    
    vec3 halfColor = color * mask;
    return mix(color, halfColor, intensity);
}

// ======================== MAIN ========================
void main()
{
    vec3 color = texture(screenTexture, TexCoords).rgb;
    
    // Create array to store effect applications
    struct Effect {
        int order;
        int type; // 1=cell, 2=cross, 3=half
    };
    
    Effect effects[3];
    int effectCount = 0;
    
    // Add enabled effects to array
    if (cellShadingOrder > 0) {
        effects[effectCount].order = cellShadingOrder;
        effects[effectCount].type = 1;
        effectCount++;
    }
    if (crosshatchOrder > 0) {
        effects[effectCount].order = crosshatchOrder;
        effects[effectCount].type = 2;
        effectCount++;
    }
    if (halftoneOrder > 0) {
        effects[effectCount].order = halftoneOrder;
        effects[effectCount].type = 3;
        effectCount++;
    }
    
    // Simple bubble sort to order effects
    for (int i = 0; i < effectCount - 1; i++) {
        for (int j = 0; j < effectCount - i - 1; j++) {
            if (effects[j].order > effects[j + 1].order) {
                Effect temp = effects[j];
                effects[j] = effects[j + 1];
                effects[j + 1] = temp;
            }
        }
    }
    
    // Apply effects in order
    for (int i = 0; i < effectCount; i++) {
        if (effects[i].type == 1) {
            color = applyCellShading(color, cellIntensity);
        }
        else if (effects[i].type == 2) {
            color = applyCrosshatch(color, crossIntensity);
        }
        else if (effects[i].type == 3) {
            color = applyHalftone(color, halfIntensity);
        }
    }
    
    FragColor = vec4(color, 1.0);
}
