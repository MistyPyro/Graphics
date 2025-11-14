#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform vec2 resolution;
uniform float sketchDensity = 5.0;
uniform float sketchIntensity = 0.8;
uniform float paperTexture = 0.3;

// Simple hash function for pseudo-random values
float hash(vec2 p) {
    return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453123);
}

// Noise function for organic texture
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

// Edge detection using Sobel operator
float edgeDetect(vec2 uv) {
    vec2 texelSize = 1.0 / resolution;
    
    float tl = length(texture(screenTexture, uv + vec2(-texelSize.x, texelSize.y)).rgb);
    float tm = length(texture(screenTexture, uv + vec2(0.0, texelSize.y)).rgb);
    float tr = length(texture(screenTexture, uv + vec2(texelSize.x, texelSize.y)).rgb);
    
    float ml = length(texture(screenTexture, uv + vec2(-texelSize.x, 0.0)).rgb);
    float mr = length(texture(screenTexture, uv + vec2(texelSize.x, 0.0)).rgb);
    
    float bl = length(texture(screenTexture, uv + vec2(-texelSize.x, -texelSize.y)).rgb);
    float bm = length(texture(screenTexture, uv + vec2(0.0, -texelSize.y)).rgb);
    float br = length(texture(screenTexture, uv + vec2(texelSize.x, -texelSize.y)).rgb);
    
    float gx = -tl - 2.0 * ml - bl + tr + 2.0 * mr + br;
    float gy = -tl - 2.0 * tm - tr + bl + 2.0 * bm + br;
    
    return length(vec2(gx, gy));
}

void main()
{
    vec4 color = texture(screenTexture, TexCoords);
    
    // Calculate luminance
    float lum = dot(color.rgb, vec3(0.299, 0.587, 0.114));
    
    // Edge detection
    float edge = edgeDetect(TexCoords);
    
    // Multiple layers of pencil strokes at different angles
    vec2 sketchCoord = TexCoords * resolution * sketchDensity;
    float stroke1 = noise(sketchCoord * 0.5);
    float stroke2 = noise(sketchCoord.yx * 0.7 + vec2(100.0));
    float stroke3 = noise(sketchCoord * 0.3 + vec2(50.0, 25.0));
    
    // Combine strokes
    float pencilTexture = (stroke1 + stroke2 * 0.5 + stroke3 * 0.3) / 1.8;
    
    // Paper texture
    float paper = noise(TexCoords * resolution * 0.5) * paperTexture;
    
    // Combine everything
    float sketch = 1.0 - (edge * 0.7 + (1.0 - lum) * 0.3) * sketchIntensity;
    sketch = sketch * (0.8 + pencilTexture * 0.2) + paper;
    
    // Add slight variation based on luminance
    sketch = mix(sketch, 1.0, lum * 0.2);
    
    vec3 finalColor = vec3(sketch);
    
    // Slight sepia tint for paper effect
    finalColor *= vec3(1.0, 0.98, 0.95);
    
    FragColor = vec4(finalColor, 1.0);
}
