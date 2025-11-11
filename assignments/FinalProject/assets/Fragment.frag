#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 UV;

uniform int shadingMode; 
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;

void main() {
    if (shadingMode == 0) {
     
        FragColor = vec4(UV.r, UV.g, 0.0, 1.0);
    }
    else if (shadingMode == 1) {
      
        FragColor = vec4(abs(Normal), 1.0);
    }
    else {
        // Shaded mode: Diffuse lighting
        vec3 norm = normalize(Normal);
        vec3 lightDir = normalize(lightPos - FragPos);
        
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 diffuse = diff * lightColor;
        
        vec3 ambient = 0.3 * lightColor;
        vec3 result = (ambient + diffuse) * vec3(0.8, 0.8, 0.8); // Object color
        
        FragColor = vec4(result, 1.0);
    }
}