/*#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 UV;

uniform vec3 buildingColor;
uniform int windowRows;
uniform int windowCols;
uniform float time;

//Fog uniforms (exponential fog hides distant buildings)
uniform bool useFog;
uniform vec3 fogColor;
uniform float fogStart;
uniform float fogEnd;
uniform float fogDensity;
uniform int fogType;
uniform vec3 viewPos;

void main() {
    //Add basic lighting to buildings so they don't look flat
    vec3 lightDir = normalize(vec3(0.5, 1.0, 0.3)); //it is directional light from above
    vec3 normal = normalize(Normal);
    float diff = max(dot(normal, lightDir), 0.0);
    
    //it creates nice lighting: ambient (0.4) + diffuse for depth
    float lighting = 0.4 + 0.6 * diff;
    
    //it applies lighting to building color (but not to windows)
    vec3 finalColor = buildingColor * lighting;
    
    bool isWindow = false;
    float windowBrightness = 0.0;
    
    if (windowRows > 0) {
        //it calculates window grid position
        float gridX = fract(UV.x * float(windowCols));
        float gridY = fract(UV.y * float(windowRows));
        
        //it is the window size with spacing (0.7 = 70% of cell)
        float windowSize = 0.7;
        isWindow = gridX > (1.0 - windowSize) / 2.0 &&
                   gridX < (1.0 + windowSize) / 2.0 &&
                   gridY > (1.0 - windowSize) / 2.0 &&
                   gridY < (1.0 + windowSize) / 2.0;
        
        if (isWindow) {
            //it creates animated window lights (flicker)
            windowBrightness = 0.6 + 0.4 * sin(time * 2.0 + UV.x * 10.0 + UV.y * 10.0);
            
            //IMPROVED: Windows are EMISSIVE (not affected by lighting)
            finalColor = vec3(1.0, 0.9, 0.7) * windowBrightness;
        }
    }
    
    //Apply fog with window glow preservation
    if (useFog) {
        float distance = length(viewPos - FragPos);
        float fogFactor;
        
        if (fogType == 0) {
            //it is linear fog
            fogFactor = clamp((fogEnd - distance) / (fogEnd - fogStart), 0.0, 1.0);
        }
        else if (fogType == 1) {
            //it is exponential fog (realistic)
            fogFactor = exp(-fogDensity * distance);
            fogFactor = clamp(fogFactor, 0.0, 1.0);
        }
        else {
            //it is exponential squared fog (best for hiding distant buildings)
            fogFactor = exp(-pow(fogDensity * distance, 2.0));
            fogFactor = clamp(fogFactor, 0.0, 1.0);
        }
        
        //Windows resist fog better because they emit light
        if (isWindow) {
            //it makes bright windows punch through fog (like real city lights)
            //Brighter windows = more fog resistance (up to 60% resistance)
            float windowFogResistance = windowBrightness * 0.6;
            fogFactor = clamp(fogFactor + windowFogResistance, 0.0, 1.0);
            
            //For very bright windows, reduce fog even more
            //this for windows that glow even in dense fog:
            fogFactor = mix(fogFactor, 1.0, windowBrightness * 0.8);
        }
        
        //it mixes fog color with building color
        finalColor = mix(fogColor, finalColor, fogFactor);
    }
    
    FragColor = vec4(finalColor, 1.0);
}*/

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