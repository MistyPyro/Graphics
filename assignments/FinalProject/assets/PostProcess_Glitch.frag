#version 330 core
out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D screenTexture;
uniform float glitchIntensity;
uniform float time;

float random(vec2 st) {
    return fract(sin(dot(st.xy, vec2(12.9898,78.233))) * 43758.5453);
}

void main() {
    vec2 uv = TexCoord;
    
    if (glitchIntensity > 0.0) {
        //it creates horizontal displacement
        float displacement = (random(vec2(uv.y * time, time)) - 0.5) * glitchIntensity * 0.1;
        uv.x += displacement;
        
        //it creates block glitches
        float blockY = floor(uv.y * 20.0 + time * 10.0);
        if (random(vec2(blockY, time)) > 0.9) {
            uv.x += (random(vec2(blockY, time * 2.0)) - 0.5) * glitchIntensity * 0.2;
        }
        
        //it creates RGB split
        float offset = glitchIntensity * 0.02;
        float r = texture(screenTexture, uv + vec2(offset, 0.0)).r;
        float g = texture(screenTexture, uv).g;
        float b = texture(screenTexture, uv - vec2(offset, 0.0)).b;
        
        FragColor = vec4(r, g, b, 1.0);
    } else {
        FragColor = texture(screenTexture, uv);
    }
}