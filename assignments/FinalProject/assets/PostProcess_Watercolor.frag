#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform vec2 resolution;
uniform float bleedAmount = 0.5;
uniform float edgeDarkening = 0.3;
uniform float paperGrain = 0.15;
uniform float colorIntensity = 1.2;

// Hash function for noise
float hash(vec2 p) {
    return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453123);
}

// 2D noise
float noise(vec2 p) {
    vec2 i = floor(p);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    
    float a = hash(i);
    float b = hash(i + vec2(1.0, 0.0));
    float c = hash(i + vec2(0.0, 1.0));
    float d = hash(i + vec2(1.0, 1.0));
    
    return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);
}

// Edge detection
float getEdge(vec2 uv) {
    vec2 texelSize = 1.0 / resolution;
    
    float center = length(texture(screenTexture, uv).rgb);
    float left = length(texture(screenTexture, uv - vec2(texelSize.x, 0.0)).rgb);
    float right = length(texture(screenTexture, uv + vec2(texelSize.x, 0.0)).rgb);
    float up = length(texture(screenTexture, uv + vec2(0.0, texelSize.y)).rgb);
    float down = length(texture(screenTexture, uv - vec2(0.0, texelSize.y)).rgb);
    
    return abs(center - left) + abs(center - right) + abs(center - up) + abs(center - down);
}

// Watercolor bleeding effect
vec3 bleedColors(vec2 uv) {
    vec2 texelSize = 1.0 / resolution;
    vec3 result = vec3(0.0);
    float totalWeight = 0.0;
    
    // Create irregular bleeding pattern
    float noiseVal = noise(uv * resolution * 0.1);
    int samples = 8;
    
    for(int i = 0; i < samples; i++) {
        float angle = float(i) * 6.28318 / float(samples) + noiseVal * 3.14159;
        float dist = (0.5 + noiseVal * 0.5) * bleedAmount;
        
        vec2 offset = vec2(cos(angle), sin(angle)) * dist * texelSize * 3.0;
        vec3 sampleColor = texture(screenTexture, uv + offset).rgb;
        
        float weight = 1.0 - length(offset) / (bleedAmount * 3.0 * length(texelSize));
        result += sampleColor * weight;
        totalWeight += weight;
    }
    
    return result / totalWeight;
}

void main()
{
    vec3 originalColor = texture(screenTexture, TexCoords).rgb;
    
    // Apply color bleeding
    vec3 bleedColor = bleedColors(TexCoords);
    
    // Mix original and bled colors
    vec3 watercolor = mix(originalColor, bleedColor, 0.6);
    
    // Enhance color saturation
    vec3 grayScale = vec3(dot(watercolor, vec3(0.299, 0.587, 0.114)));
    watercolor = mix(grayScale, watercolor, colorIntensity);
    
    // Edge darkening (characteristic of watercolor)
    float edge = getEdge(TexCoords);
    watercolor = mix(watercolor, watercolor * 0.5, edge * edgeDarkening);
    
    // Paper texture/grain
    float paper = noise(TexCoords * resolution * 2.0);
    watercolor += (paper - 0.5) * paperGrain;
    
    // Add subtle color variation for organic feel
    float colorNoise = noise(TexCoords * resolution * 0.5);
    watercolor *= 0.95 + colorNoise * 0.1;
    
    // Slightly wash out highlights (watercolor characteristic)
    float lum = dot(watercolor, vec3(0.299, 0.587, 0.114));
    if(lum > 0.7) {
        watercolor = mix(watercolor, vec3(1.0), (lum - 0.7) * 0.3);
    }
    
    FragColor = vec4(watercolor, 1.0);
}
