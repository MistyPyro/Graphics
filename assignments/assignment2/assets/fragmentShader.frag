#version 330 core
out vec4 FragColor;
in vec4 ourColor;
in vec2 uv;

uniform float uTime;//time
uniform float uScale;      // Controls pattern size
uniform float uSpeed;      // Controls animation speed  
uniform float uMixFactor;  // Controls color mixing



void main()
{
vec2 UVmod = uv; //sets the UVmod to the uv value due to tje om variables is ment to be read-only
UVmod.x+=uTime*uSpeed*20.0;//0.15;
    UVmod.y+=tan(UVmod.x*3.0)*sin(UVmod.x*4.0)*0.3; //add some waves 
    UVmod*=25.0;//10.0;//creates the pattern and its reperation 
  
    UVmod = floor(UVmod);//makes the cells with the floor function
  

    // Time varying pixel color
    //smothstep(min,max,value) reutrn 0-1
     float d = smoothstep(0.3, 0.7, length(fract(uv * uScale))); //creates a gradient 
    //float d = smoothstep(0.5-0.07, 0.5+0.07,0.5+0.07);
    //a vec3 of color that holds and animation that is made using cos 
    vec3 col = 0.5 + 0.5*cos(uTime+UVmod.xyx+vec3(0,2,4));
    //a vec3 of color that holds and animation that is made using sin
    vec3 col2 = 0.5 + 0.5*sin(uTime+UVmod.xyx+vec3(0,2,4));
    //mixes the two animated colors and the smoothstep value that was made and maskes and uniforms it/them
    vec3 colMix = mix(col,col2,d*uMixFactor);
float s = mod(UVmod.x+UVmod.y,2.0);
s = smoothstep(s,s,s);
FragColor = vec4(colMix * (0.7 + s * 0.7),1.0);
//FragColor = vec4(UV, 0.0, 1.0);
  // FragColor = vec4(ourColor, 1.0);
}