#version 330 core
out vec4 FragColor;
in vec4 ourColor;
in vec2 uv;

uniform float uTime;


void main()
{
vec2 UVmod = uv; //sets the UVmod to the uv value due to tje om variables is ment to be read-only
UVmod.x+=uTime*0.15;
    UVmod.y+=sin(UVmod.x*4.0)*0.2;
    UVmod*=10.0;
  
    UVmod = floor(UVmod);
  

    // Time varying pixel color
    //smothstep(min,max,value) reutrn 0-1
    float d = smoothstep(0.5-0.07, 0.5+0.07,0.5+0.07);
    //a vec3 of color that holds and animation that is made using cos 
    vec3 col = 0.5 + 0.5*cos(uTime+UVmod.xyx+vec3(0,2,4));
    //a vec3 of color that holds and animation that is made using sin
    vec3 col2 = 0.5 + 0.5*sin(uTime+UVmod.xyx+vec3(0,2,4));
    //mixes the two animated colors and the smoothstep value that was made
    vec3 colMix = mix(col,col2,d);
float s = mod(UVmod.x+UVmod.y,2.0);

FragColor = vec4(colMix,1.0);
//FragColor = vec4(UV, 0.0, 1.0);
  // FragColor = vec4(ourColor, 1.0);
}