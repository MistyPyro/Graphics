#version 330 core
out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D screenTexture;
uniform float impactFlash;
uniform vec3 flashColor;

void main() {
    vec3 color = texture(screenTexture, TexCoord).rgb;
    
    if (impactFlash > 0.0) {
        //it creates radial flash from center
        vec2 center = vec2(0.5, 0.5);
        float dist = distance(TexCoord, center);
        float radialFlash = 1.0 - smoothstep(0.0, 0.8, dist);
        
        //it applies flash with fade
        float flashAmount = impactFlash * radialFlash;
        color = mix(color, flashColor, flashAmount * 0.6);
        
        //it adds white edge
        color += vec3(flashAmount * 0.3);
    }
    
    FragColor = vec4(color, 1.0);
}