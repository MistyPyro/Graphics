#version 330 core
out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D screenTexture;
uniform float borderSize;
uniform bool useComicBorders;

void main() {
    vec3 color = texture(screenTexture, TexCoord).rgb;
    
    if (useComicBorders) {
        //it creates thick black panel borders
        float edge = 0.0;
        if (TexCoord.x < borderSize || TexCoord.x > 1.0 - borderSize ||
            TexCoord.y < borderSize || TexCoord.y > 1.0 - borderSize) {
            edge = 1.0;
        }
        
        //it adds slight grunge to borders
        float noise = fract(sin(dot(TexCoord, vec2(12.9898, 78.233))) * 43758.5453);
        edge = mix(edge, edge * noise, 0.1);
        
        //it blends black border
        color = mix(color, vec3(0.0), edge);
    }
    
    FragColor = vec4(color, 1.0);
}