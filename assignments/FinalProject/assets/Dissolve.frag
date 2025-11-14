#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec3 WorldPos;

uniform vec3 viewPos;
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 objectColor;
uniform float dissolveAmount = 0.5; // 0.0 = solid, 1.0 = fully dissolved
uniform float edgeWidth = 0.1;
uniform vec3 edgeColor = vec3(1.0, 0.5, 0.0); // Orange/fire edge
uniform float noiseScale = 3.0;

// Improved 3D noise function
float hash(vec3 p) {
    p = fract(p * 0.3183099 + 0.1);
    p *= 17.0;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}

float noise(vec3 x) {
    vec3 i = floor(x);
    vec3 f = fract(x);
    f = f * f * (3.0 - 2.0 * f);
    
    return mix(mix(mix(hash(i + vec3(0, 0, 0)), 
                       hash(i + vec3(1, 0, 0)), f.x),
                   mix(hash(i + vec3(0, 1, 0)), 
                       hash(i + vec3(1, 1, 0)), f.x), f.y),
               mix(mix(hash(i + vec3(0, 0, 1)), 
                       hash(i + vec3(1, 0, 1)), f.x),
                   mix(hash(i + vec3(0, 1, 1)), 
                       hash(i + vec3(1, 1, 1)), f.x), f.y), f.z);
}

// Fractal noise for more detail
float fbm(vec3 p) {
    float value = 0.0;
    float amplitude = 0.5;
    float frequency = 1.0;
    
    for(int i = 0; i < 4; i++) {
        value += amplitude * noise(p * frequency);
        frequency *= 2.0;
        amplitude *= 0.5;
    }
    return value;
}

void main()
{
    // Generate noise value for this fragment
    float noiseValue = fbm(WorldPos * noiseScale);
    
    // Discard fragments based on dissolve amount
    if(noiseValue < dissolveAmount) {
        discard;
    }
    
    // Calculate basic lighting
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    
    // Ambient
    float ambientStrength = 0.3;
    vec3 ambient = ambientStrength * lightColor;
    
    // Diffuse
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;
    
    // Specular
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    vec3 specular = 0.5 * spec * lightColor;
    
    vec3 result = (ambient + diffuse + specular) * objectColor;
    
    // Add glowing edge effect near dissolve boundary
    float edgeFactor = smoothstep(dissolveAmount, dissolveAmount + edgeWidth, noiseValue);
    vec3 glowColor = mix(edgeColor, vec3(0.0), edgeFactor);
    result += glowColor * (1.0 - edgeFactor) * 2.0;
    
    // Add particle-like glow
    float distanceFromEdge = noiseValue - dissolveAmount;
    if(distanceFromEdge < edgeWidth) {
        float glow = 1.0 - (distanceFromEdge / edgeWidth);
        result += edgeColor * glow * 0.5;
    }
    
    FragColor = vec4(result, 1.0);
}
