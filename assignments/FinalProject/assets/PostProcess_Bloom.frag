#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform vec2 resolution;
uniform float threshold;
uniform float intensity;
uniform int blurPasses;

vec3 extractBrightness(vec3 color) {
    float brightness = dot(color, vec3(0.2126, 0.7152, 0.0722));
    if (brightness > threshold) {
        return color;
    }
    return vec3(0.0);
}

vec3 gaussianBlur(sampler2D tex, vec2 uv, vec2 direction) {
    vec3 result = vec3(0.0);
    vec2 off1 = vec2(1.3846153846) * direction;
    vec2 off2 = vec2(3.2307692308) * direction;
    
    result += texture(tex, uv).rgb * 0.2270270270;
    result += texture(tex, uv + (off1 / resolution)).rgb * 0.3162162162;
    result += texture(tex, uv - (off1 / resolution)).rgb * 0.3162162162;
    result += texture(tex, uv + (off2 / resolution)).rgb * 0.0702702703;
    result += texture(tex, uv - (off2 / resolution)).rgb * 0.0702702703;
    
    return result;
}

void main() {
    vec3 color = texture(screenTexture, TexCoords).rgb;
    vec3 bright = extractBrightness(color);
    
    //it the simple blur approximation
    vec3 blurred = vec3(0.0);
    float totalWeight = 0.0;
    
    for (int i = -blurPasses; i <= blurPasses; i++) {
        for (int j = -blurPasses; j <= blurPasses; j++) {
            vec2 offset = vec2(float(i), float(j)) / resolution;
            float weight = 1.0 / (1.0 + length(vec2(i, j)));
            blurred += extractBrightness(texture(screenTexture, TexCoords + offset).rgb) * weight;
            totalWeight += weight;
        }
    }
    blurred /= totalWeight;
    
    FragColor = vec4(color + blurred * intensity, 1.0);
}