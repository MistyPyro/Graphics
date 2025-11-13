#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform float hatchScale;
uniform float hatchRotation;
uniform vec2 resolution;

// Crosshatch pattern function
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

void main()
{
    vec3 color = texture(screenTexture, TexCoords).rgb;
    
    // Calculate luminance
    float luminance = dot(color, vec3(0.299, 0.587, 0.114));
    
    // Apply crosshatch pattern
    vec2 uv = TexCoords * resolution;
    float hatch = crosshatch(uv, luminance);
    
    // Blend original color with hatch pattern
    vec3 finalColor = color * (1.0 - hatch * 0.7);
    
    FragColor = vec4(finalColor, 1.0);
}
