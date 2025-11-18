#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 viewPos;
uniform vec3 xrayColor = vec3(0.0, 0.8, 1.0); // Cyan/blue X-ray color
uniform float rimPower = 3.0;
uniform float transparency = 0.3;
uniform float rimIntensity = 1.5;
uniform float innerGlow = 0.2;

void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    
    // Fresnel/rim lighting effect
    float rimFactor = 1.0 - max(dot(norm, viewDir), 0.0);
    rimFactor = pow(rimFactor, rimPower);
    

    // Create inner glow (inverted rim)
    float innerFactor = max(dot(norm, viewDir), 0.0);
    innerFactor = pow(innerFactor, 2.0);
    
    // Combine rim and inner glow
    vec3 color = xrayColor * rimFactor * rimIntensity;
    color += xrayColor * innerFactor * innerGlow;
    
    // Add some depth variation
    float depth = length(viewPos - FragPos);
    float depthFade = smoothstep(10.0, 0.0, depth);
    color *= depthFade;
    
    // Calculate final alpha
    float alpha = transparency + rimFactor * (1.0 - transparency);
    
    FragColor = vec4(color, alpha);
}
