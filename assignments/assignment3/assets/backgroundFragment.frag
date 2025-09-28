#version 330 core
out vec4 FragColor;
in vec4 ourColor;
in vec2 TexCoord;

uniform sampler2D backgroundTile; // samples the backgroundTile texture 
uniform sampler2D backgroundOverlay; // samples the backgroundOverlay texture  

uniform float uTime; // time for animation 
uniform float uSpeed; // animation speed  
uniform float uOverlayMix; // amount that the overlay mix will be 

void main()
{
    // Background logic - this is the "if (isBackground)" branch from your original shader
    
    vec2 animationtex = TexCoord; // creates a vec2 called animationtex and sets it to TexCoord by it making a vec2 called animationtex and sets it to the value of TexCoord that is a in vec 2
    animationtex.x += uTime * uSpeed * 2.75; // animates the x position by it sets the x coord of animationtex to be = to itself + utime * uspeed * 0.75 to start animatiing the x postion
    animationtex.y += sin(uTime * uSpeed) * 0.7 * sin(uTime * uSpeed * 25); // creates bobbing sin wave animation on y and it does that by it sets the y coord of animationtex to be = to itself + the sin of (uTime * uSpped) * 0.7 which animates it to the sin wave to make a 
//little sin wave/bobbing animation also adding * sin to make the shaking more intense


    // Sample the tile texture with animation
    //it makes a vec4 callted titleclor and it sets it to the vaule of texture with the vaules of the backgroundTile 
    //and animationtex passes into it setting the tilecolor   
    vec4 tileColor = texture(backgroundTile, animationtex);
        
    // Calculate overlay coordinates
    vec2 overlayCoords = TexCoord; //it sets vec2 of overlayCoords to be the value of texCord / utilescale to get where the overlay "needs to happen"
    overlayCoords.x += uTime * uSpeed; // animate overlay x position and then it sets the overlayCoords of x to be = to itself plus utime * uspeed to start animating it 
    overlayCoords.y += sin(overlayCoords.x * 4.0) * 0.3 * cos(overlayCoords.x * 4.0); // sin wave animation on y and then it sets the overlayCoords of y to be = to itself plus sin of overlaycoords.x times 4 and that all times 0.3 to animate
//it on the sin wave

    // Sample the overlay texture 
    vec4 overlayColor = texture(backgroundOverlay, animationtex);
        
    // Mix the two background textures Mix the two background textures by setting the final color to be a mix of tilecolor, overlaycolor, and uoverlaymix 
    vec4 finalColor = mix(tileColor, overlayColor, uOverlayMix); 
        
    FragColor = finalColor;//it sets the final color/fragcolor to be the value of finalcolor 
}