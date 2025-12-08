#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 buildingColor;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform int windowRows;
uniform int windowCols;
uniform float time;

void main()
{
    //it creates the window pattern
    vec2 gridUV = fract(TexCoords * vec2(windowCols, windowRows));
    
    //the windows frame
    float windowBorder = 0.1;
    bool isWindow = gridUV.x > windowBorder && gridUV.x < (1.0 - windowBorder) &&
                    gridUV.y > windowBorder && gridUV.y < (1.0 - windowBorder);
    
    vec3 baseColor = buildingColor;
    
    if (isWindow) {
        //randomize window lights 
        float windowId = floor(TexCoords.x * windowCols) + 
                        floor(TexCoords.y * windowRows) * windowCols;
        float randomness = fract(sin(windowId * 12.9898) * 43758.5453);
        
        //it make some windows are lit, some aren't
        if (randomness > 0.3) {
            // Flickering window light
            float flicker = 0.9 + 0.1 * sin(time * 10.0 + windowId);
            baseColor = vec3(1.0, 0.9, 0.6) * flicker; // Warm light
        } else {
            baseColor = vec3(0.1, 0.1, 0.15); // Dark window
        }
    }
    
    // Simple lighting
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    
    vec3 ambient = 0.3 * baseColor;
    vec3 diffuse = diff * baseColor;
    
    vec3 result = ambient + diffuse * 0.7;
    
    FragColor = vec4(result, 1.0);
}