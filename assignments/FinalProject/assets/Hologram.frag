#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec3 WorldPos;

uniform vec3 viewPos;
uniform float time;
uniform vec3 holoColor = vec3(0.0, 1.0, 0.8); // Cyan/green hologram
uniform float scanLineFrequency = 20.0;
uniform float scanLineSpeed = 2.0;
uniform float glitchIntensity = 0.3;
uniform float rimPower = 2.0;
uniform float transparency = 0.4;
uniform float flickerSpeed = 5.0;

// Hash for glitch effect
float hash(float n) {
    return fract(sin(n) * 43758.5453123);
}

// Noise for glitches
float noise(float x) {
    float i = floor(x);
    float f = fract(x);
    f = f * f * (3.0 - 2.0 * f);
    return mix(hash(i), hash(i + 1.0), f);
}

void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    
    // Fresnel/rim lighting
    float rimFactor = 1.0 - max(dot(norm, viewDir), 0.0);
    rimFactor = pow(rimFactor, rimPower);
    
    // Scan lines
    float scanLine = sin((FragPos.y + time * scanLineSpeed) * scanLineFrequency);
    scanLine = smoothstep(0.3, 0.7, scanLine);
    
    // Horizontal scan effect
    float horizontalScan = sin((WorldPos.y * 10.0) + time * 3.0) * 0.5 + 0.5;
    
    // Glitch effect
    float glitchTime = floor(time * flickerSpeed);
    float glitch = noise(glitchTime + FragPos.y * 10.0);
    glitch = step(1.0 - glitchIntensity, glitch);
    
    // Random flicker
    float flicker = noise(time * flickerSpeed) * 0.3 + 0.7;
    
    // Color shift during glitch
    vec3 color = holoColor;
    if(glitch > 0.5) {
        color.r += 0.2;
        color.g -= 0.1;
    }
    
    // Combine effects
    float intensity = rimFactor * 1.5 + scanLine * 0.3 + horizontalScan * 0.2;
    intensity *= flicker;
    
    color *= intensity;
    
    // Add core color with less intensity
    color += holoColor * 0.2;
    
    // Grid pattern for tech look
    float grid = 0.0;
    vec2 gridCoord = WorldPos.xz * 5.0;
    if(fract(gridCoord.x) < 0.05 || fract(gridCoord.y) < 0.05) {
        grid = 0.3;
    }
    color += holoColor * grid * flicker;
    
    // Scanline interference
    float interference = sin(time * 10.0 + FragPos.x * 100.0) * 0.05;
    color += vec3(interference);
    
    // Edge glow
    color += holoColor * rimFactor * 0.5;
    
    // Calculate alpha
    float alpha = transparency + rimFactor * 0.4 + scanLine * 0.1;
    alpha *= flicker;
    
    // Glitch alpha distortion
    if(glitch > 0.5) {
        alpha *= 0.7;
    }
    
    FragColor = vec4(color, alpha);
}
