#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform vec2 resolution;
uniform float strength;

void main() {
    vec2 texelSize = 1.0 / resolution;
    
    vec3 tl = texture(screenTexture, TexCoords + vec2(-texelSize.x, texelSize.y)).rgb;
    vec3 tc = texture(screenTexture, TexCoords + vec2(0.0, texelSize.y)).rgb;
    vec3 tr = texture(screenTexture, TexCoords + vec2(texelSize.x, texelSize.y)).rgb;
    
    vec3 ml = texture(screenTexture, TexCoords + vec2(-texelSize.x, 0.0)).rgb;
    vec3 mc = texture(screenTexture, TexCoords).rgb;
    vec3 mr = texture(screenTexture, TexCoords + vec2(texelSize.x, 0.0)).rgb;
    
    vec3 bl = texture(screenTexture, TexCoords + vec2(-texelSize.x, -texelSize.y)).rgb;
    vec3 bc = texture(screenTexture, TexCoords + vec2(0.0, -texelSize.y)).rgb;
    vec3 br = texture(screenTexture, TexCoords + vec2(texelSize.x, -texelSize.y)).rgb;
    
    vec3 emboss = -tl - 2.0 * tc - tr + bl + 2.0 * bc + br;
    vec3 result = vec3(0.5) + emboss * strength;
    
    FragColor = vec4(result, 1.0);
}