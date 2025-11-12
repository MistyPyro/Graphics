#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform vec3 objectColor;

uniform float ambientK;
uniform float diffuseK;
uniform float specularK;
uniform float shininess;

uniform bool useCrosshatch;
uniform float hatchScale;      // Controls density of hatching lines
uniform float hatchRotation;   // Rotation angle for hatching

// Function to create hatching pattern based on intensity
float hatch(vec2 uv, float density, float angle, float threshold) {
    // Rotate UV coordinates
    float s = sin(angle);
    float c = cos(angle);
    mat2 rotMatrix = mat2(c, -s, s, c);
    vec2 rotUV = rotMatrix * uv;
    
    // Create line pattern
    float line = fract(rotUV.y * density);
    return smoothstep(threshold - 0.1, threshold + 0.1, line);
}

void main()
{
    // Calculate basic Phong lighting
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    
    // Ambient
    vec3 ambient = ambientK * lightColor;
    
    // Diffuse
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diffuseK * diff * lightColor;
    
    // Specular
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular = specularK * spec * lightColor;
    
    // Calculate total lighting intensity
    float intensity = (ambient.r + diffuse.r + specular.r) / 3.0;
    
    if (useCrosshatch) {
        // Use screen-space coordinates scaled by hatchScale
        vec2 hatchUV = FragPos.xy * hatchScale;
        
        // Layer multiple hatching patterns based on intensity
        float hatchValue = 1.0;
        
        // Darkest areas crossed hatching (4 directions)
        if (intensity < 0.25) {
            hatchValue *= hatch(hatchUV, 10.0, hatchRotation, 0.5);
            hatchValue *= hatch(hatchUV, 10.0, hatchRotation + 1.571, 0.5); // +90 degrees
            hatchValue *= hatch(hatchUV, 10.0, hatchRotation + 0.785, 0.5); // +45 degrees
            hatchValue *= hatch(hatchUV, 10.0, hatchRotation + 2.356, 0.5); // +135 degrees
        }
        // Dark areas triple hatching
        else if (intensity < 0.4) {
            hatchValue *= hatch(hatchUV, 10.0, hatchRotation, 0.5);
            hatchValue *= hatch(hatchUV, 10.0, hatchRotation + 1.571, 0.5);
            hatchValue *= hatch(hatchUV, 10.0, hatchRotation + 0.785, 0.5);
        }
        // Medium areas cross hatching
        else if (intensity < 0.6) {
            hatchValue *= hatch(hatchUV, 10.0, hatchRotation, 0.5);
            hatchValue *= hatch(hatchUV, 10.0, hatchRotation + 1.571, 0.5);
        }
        // Light areas single hatching
        else if (intensity < 0.8) {
            hatchValue *= hatch(hatchUV, 10.0, hatchRotation, 0.5);
        }
        // Lightest areas no hatching
        
        vec3 result = objectColor * lightColor * hatchValue;
        FragColor = vec4(result, 1.0);
    }
    else {
        // Standard Phong shading
        vec3 result = (ambient + diffuse + specular) * objectColor;
        FragColor = vec4(result, 1.0);
    }
}

