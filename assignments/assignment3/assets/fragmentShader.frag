#version 330 core
out vec4 FragColor;
in vec4 ourColor;
in vec2 uv;
in vec2 TexCoord;


uniform sampler2D ourTexture;

uniform float uTime;//time for animation 
uniform float uScale;// the pattern size
uniform float uxScale; //the scale of the gradient 
uniform float uSpeed;// the animation speed  
uniform float uMixFactor;// the color mixing
uniform float uBreathSpeed;// the gradient speed
uniform float uCheckerSmooth;// the checker speed
uniform sampler2D backgroundTile;    
uniform sampler2D backgroundOverlay; 
uniform sampler2D characterTexture;  


uniform bool isBackground;
uniform float uOverlayMix;  
uniform float uTileScale;  


void main()
{
 if (isBackground) {

vec2 animationtex = TexCoord;
animationtex.x += uTime * uSpeed * 0.75;
animationtex.y+= sin(uTime * uSpeed) * 0.7;

vec4 tileColor = texture(backgroundTile, animationtex);
        

vec2 overlayCoords = TexCoord / uTileScale; // Convert back to 0-1 range for overlay


vec4 overlayColor = texture(backgroundOverlay, animationtex);

overlayCoords.x +=uTime*uSpeed;

overlayCoords.y += sin(overlayCoords.x*4.0)*0.3;
        
        // Mix the two background textures
vec4 finalColor = mix(tileColor, overlayColor, uOverlayMix);
        
        FragColor = finalColor;
    }
    else {
    
   vec4 charColor = texture(characterTexture, TexCoord);
  
   charColor.a *= 0.9; // Make the charactersprite texture semi-transparent
   charColor *= ourColor;      
   FragColor = charColor;
    }
//FragColor = texture(ourTexture, TexCoord*vec4);

   /* vec2 UVmod = uv; //sets the UVmod to the uv value due to the input variables is ment to be read-only

    UVmod.x+=uTime*uSpeed; //this moves the pattern horizontally over time using uTime and uSpeed 

    UVmod.y+=tan(UVmod.x*3.0)*sin(UVmod.x*4.0)*0.3; //add some vertical waves with distortion that is based on position and creates a wavy movment using tan and sin  

    UVmod*=uScale;//creates the pattern and its reperation and it scales up the coordinates to create the repating pattern and the higher the number the smaller the pattern is 
  
    UVmod = floor(UVmod);//creates the more "hidden" cells by flooring the coordnates and makes a smooth gradient into more of a step pattern

    
    //smothstep(min,max,value) reutrn 0-1 and creates a circular geadient in each of the patterns and it uses fract to create a repating 0-1 value for each of the patterns
    //then it uses length to covert it all to the distance from the cells center
    // Map sin(-1 to 1) to your desired range (minVal to maxVal)
    // uses sin and utime to make the grid fades in/out by changing the gradient sharpness and making it look like it grows 
float gridSharpness = 1.2 + 0.1 * (0.5 + 0.5 * sin(uTime * uBreathSpeed)); 
float d = smoothstep(sin(uTime*0.35), gridSharpness, length(fract(uv * uxScale)));
    
    //float d = smoothstep(0.3, 0.4*uTime, length(fract(uv * uScale))); //creates a gradient 

    //a vec3 of color that holds and animation that is made using cos and it uses UVmodxyx swizzle coordinates for the RGB values and it has a vec3 that adds a phase offset for each
    //of the colors and then the 0.5 + 0.5*cos maps cos from -1, 1 to 0,1 ranges 
    vec3 col = 0.5 + 0.5*cos(uTime+UVmod.xyx+vec3(0,2,4));

    //a vec3 of color that holds and animation that is made using sin and it uses UVmodxyx swizzle coordinates for the RGB values and it has a vec3 that adds a phase offset for each
    //of the colors and then the 0.5 + 0.5*cos maps sin from -1, 1 to 0,1 ranges 
    vec3 col2 = 0.5 + 0.5*sin(uTime+UVmod.xyx+vec3(0,2,4));

    //mixes the two animated colors and the smoothstep value that was made and maskes and uniforms it/them
    vec3 colMix = mix(col,col2,d*uMixFactor);

    //makes a checker board pattern baesed on the coordinates passed in 
    float s = mod(UVmod.x+UVmod.y,2.0);

    //applys the smoothstep using the s 
    s = smoothstep(0.0,uCheckerSmooth,s); 
    FragColor = texture(ourTexture, TexCoord)*vec4 (colMix * (0.7 + s * 0.7),1.0);*/

    //applys brightness changes and sets the aphla value to 1.0
    //FragColor = vec4(colMix * (0.7 + s * 0.7),1.0);
}