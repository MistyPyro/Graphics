#version 330 core
out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D screenTexture;
uniform float speedLineIntensity;
uniform vec2 speedCenter;
uniform float time;

void main() {
    vec3 color = texture(screenTexture, TexCoord).rgb;
    
    if (speedLineIntensity > 0.0) {
        //it calculates direction from center
        vec2 dir = TexCoord - speedCenter;
        float dist = length(dir);
        float angle = atan(dir.y, dir.x);
        
        //it creates radial lines
        float lines = abs(sin(angle * 15.0 + dist * 30.0 - time * 10.0));
        lines = smoothstep(0.7, 1.0, lines);
        
        //it applies lines based on distance from center
        float lineFade = speedLineIntensity * (1.0 - smoothstep(0.0, 0.7, dist));
        color += vec3(lines * lineFade * 0.3);
    }
    
    FragColor = vec4(color, 1.0);
}