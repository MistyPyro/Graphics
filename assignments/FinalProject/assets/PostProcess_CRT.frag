#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform vec2 resolution;
uniform float curvature;
uniform float scanlineIntensity;
uniform float scanlineCount;

vec2 curveRemapUV(vec2 uv) {
    uv = uv * 2.0 - 1.0;
    vec2 offset = abs(uv.yx) / vec2(curvature, curvature);
    uv = uv + uv * offset * offset;
    uv = uv * 0.5 + 0.5;
    return uv;
}

void main() {
    vec2 uv = curveRemapUV(TexCoords);
    
    // Check if outside screen bounds
    if (uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0 || uv.y > 1.0) {
        FragColor = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }
    
    vec3 color = texture(screenTexture, uv).rgb;
    
    // Scanlines
    float scanline = sin(uv.y * scanlineCount * 3.14159) * 0.5 + 0.5;
    color *= 1.0 - scanlineIntensity + scanline * scanlineIntensity;
    
    // Vignette
    float vignette = smoothstep(0.8, 0.2, length(uv - 0.5));
    color *= vignette;
    
    FragColor = vec4(color, 1.0);
}