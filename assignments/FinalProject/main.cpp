
#include <stdio.h>
#include <math.h>

#include <ew/external/glad.h>
#include <ew/ewMath/ewMath.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>
#include <Aaron/Shader.h>
#include <ew/external/stb_image.h>
#include <Aaron/Texture2D.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include "Aaron/Mesh.h"
#include "Aaron/MeshGenerator.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "Aaron/FrameBuffer.h"
#include "Aaron/Model.h"
#include "Aaron/CityGenerator.h"
#include "Aaron/TrafficManager.h"


//Website: https://www.khronos.org/opengl/wiki/
//Pendulum Physics(for Web Swinging)
//Video: "Coding Challenge #93: Double Pendulum" - The Coding Train

//YouTube : https://www.youtube.com/watch?v=uWzPe_S-RVE
//for : Pendulum physics concepts adapted for web - swinging
//Article : "Game Physics: Rope Physics"
//https ://www.gamedev.net/tutorials/programming/math-and-physics/
//for : Constraint - based rope / web physics

//GLM Math Library
//Website : https://github.com/g-truc/glm
// for : Vector / matrix math operations

//Cell Shading / Toon Shading
//Video : "Toon Shader Tutorial" - Brackeys
//YouTube : https://www.youtube.com/watch?v=RMt6DcaMxcE
//for : Cell shading technique concepts

//Article : "Cel Shading" - Lighthouse3D
//Website : http://www.lighthouse3d.com/tutorials/glsl-tutorial/toon-shader-version-ii/
//for : Edge detection and color quantization

//Chromatic Aberration
//Article : "Chromatic Aberration Post-Processing"
//Website : https ://docs.unity3d.com/Packages/com.unity.postprocessing@2.0/manual/Chromatic-Aberration.html
//for : RGB channel separation technique

//LearnOpenGL Cubemaps
//Website : https://learnopengl.com/Advanced-OpenGL/Cubemaps
//for : Skybox implementation technique

//AABB Collision Detection
//Article : "Axis-Aligned Bounding Box Collision"
//Website : https ://developer.mozilla.org/en-US/docs/Games/Techniques/3D_collision_detection
//for : Building collision detection

//Ray Casting
// Article : "Ray-Box Intersection"
// Website : https ://www.scratchapixel.com/lessons/3d-basic-rendering/minimal-ray-tracer-rendering-simple-shapes/ray-box-intersection
//for : Web shooting raycast implementation

//Refresher OpenGl
//Video : Welcome to OpenGL - The Cherno
//YouTube : https://www.youtube.com/watch?v=W3gAzLwfIP0&list=PLlrATfBNZ98foTJPJ_Ev03o2oq3-GGOS2
//for : a refessher and just small reminders

//small shader and blender help 
//Video : Shader Graph Tutorilas playlist and Introduction to Blender 
//YouTube : https://www.youtube.com/@Brackeys/playlists
//for: Shader effects, post-processing


//ThinMatrix - 3D Game Programming
//Channel : https://www.youtube.com/user/ThinMatrixKey Series:
//"OpenGL 3D Game Tutorial" (entire series)
//https ://www.youtube.com/playlist?list=PLRIWtICgwaX0u7Rf9zkZhLoLuZVfUksDP
//Mainly episodes 1 - 5 : Camera, terrain, entities
// "OpenGL Water Tutorial" (for reflection / shader effects)
//https ://www.youtube.com/playlist?list=PLRIWtICgwaX23jiqVByUs0bqhnalNTNZh

//Brackeys(Unity but shader concepts apply)
//Channel: https://www.youtube.com/c/Brackeys
//Key Videos :
//"Toon Shader Tutorial"
//https ://www.youtube.com/watch?v=RMt6DcaMxcE
//for : Cell shading concepts
//"Post Processing Effects"
//https ://www.youtube.com/watch?v=9tjYz6Ab0oc

//Victor Gordan - Modern OpenGL
//Channel : https://www.youtube.com/c/VictorGordan
//Full Tutorial Series :
//"OpenGL Tutorial" (22 videos)
//https ://www.youtube.com/playlist?list=PLPaoO-vpZnumdcb4tZc4x5Q-v7CkrQ6M-

//Coding Train(Physics)
//Channel: https://www.youtube.com/c/TheCodingTrain
//Physics Videos :
//"Coding Challenge #93: Double Pendulum"
//https ://www.youtube.com/watch?v=uWzPe_S-RVE
//for : Pendulum physics(web swing)
//"Coding Challenge #159: Simple Pendulum Simulation"
//https ://www.youtube.com/watch?v=NBWMtlbbOag
// "Coding Challenge #36: Blobby"
//https ://www.youtube.com/watch?v=rX5p-QRP6R4
//for : Physics simulation concepts

//Shader Programming
//"The Book of Shaders"
//https://thebookofshaders.com/
//Shadertoy(for effect inspiration)
//https ://www.shadertoy.com/
//Catlike Coding - Rendering Tutorials
// https ://catlikecoding.com/unity/tutorials/rendering/

//"Cel Shading Tutorial" - Roystan
//https ://roystan.net/articles/toon-shader.html
//for : Cartoon outline and banding

//"Procedural Generation in Games" - Sebastian Lague
//https ://www.youtube.com/watch?v=wbpMiKiSKm8&list=PLFt_AvWsXl0eBW2EiBtl_sxmDtSgZBxB3
//"Procedural City Generation" - Brackeys
//https ://www.youtube.com/watch?v=dycHQFEz8VI
//Wave Function Collapse(advanced)
//https ://www.youtube.com/watch?v=2SuvO4Gi7uY
//for : Grid - based generation concepts

//Physics Simulation
//"Game Physics in One Video" - Erin Catto(Box2D creator)
//https://www.youtube.com/watch?v=7_nKOET6zwI
//for : Physics fundamentals
//"Verlet Integration Tutorial"
//https://www.youtube.com/watch?v=3HjO_RGIjCU
//for : Physics integration method

//Collision Detection
//"AABB Collision Detection Tutorial"
//https://www.youtube.com/watch?v=8JJ-4JgR7Dg
//for : Building collision
//"Ray Casting Tutorial"
//https ://www.youtube.com/watch?v=TOEi6T2mtHo
//for : Web shooting raycast
// "3D Collision Detection" - javidx9
//https ://www.youtube.com/watch?v=D2a5fHX-Qrs

//"Understanding Matrices" - 3Blue1Brown
//https ://www.youtube.com/watch?v=kjBOesZCoqc&list=PLZHQObOWTQDPD3MizzM2xVFitgF8hE_ab
//"Quaternions Explained" - 3Blue1Brown
//https ://www.youtube.com/watch?v=d4EgbgTm0Bg

//OpenGL Wiki(Khronos)
//https://www.khronos.org/opengl/wiki/Main_Page
//https://www.khronos.org/opengl/wiki/Framebuffer_Object
//https://www.khronos.org/opengl/wiki/Blending
//GLSL Language Specification
//https ://www.khronos.org/registry/OpenGL/specs/gl/GLSLangSpec.4.60.pdf
//OpenGL Reference Pages
//https ://www.khronos.org/registry/OpenGL-Refpages/gl4/

//"Real-Time Rendering" (book reference)
//Website: https://www.realtimerendering.com/
//for : Advanced rendering techniques
//"Physically Based Rendering" (PBR book)
//https ://www.pbr-book.org/
// for : Rendering theory

//and more that I may have forgotten sorry 

//they are forward declarations of callback functions
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window, myLib::CityGenerator* city);

//they are the settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;
bool blinn = false; //it sets the blinn bool to false at the start 
bool blinnKeyPressed = false; //it sets and makes the blinnKeyPressed to false
bool rightMousePressed = false; //it sets and makes the rightMousePressed bool to be false at the start 

bool wireFrameMode = false;//it makes so wireframe mode can be toggled on and off 
int shadingMode = 2; //it changes the shading mode based on the value  0=UV, 1=Normal 2=Shading 

//they are the camera settings
//they are the camera's position, front, and up vectors all set as vec3
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f); //it is the camera's position in the world space
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f); //it is the direction that the camera is facing 
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f); //it is the up vector for the camera's orientation

bool firstMouse = true; //it sets the firstMouse to be true 
bool isPerspective = true; //it sets the isPerspective to be true 
float yaw = -90.0f;	//it is the horizontal rotation 
float pitch = 0.0f; //it is the vertical rotation 
float lastX = 800.0f / 2.0; //it is the last mouse x position 
float lastY = 600.0 / 2.0; //it is the last mouse y position 
float fov = 60.0f; //it is the field of view 

//they are the timing variables
float deltaTime = 0.0f;	//it is the time between current frame and last frame
float lastFrame = 0.0f;

//they are the lighting settings
glm::vec3 lightPos(1.2f, 1.0f, 2.0f); //it creates a vec3 for the light's position and sets it 
glm::vec3 lightColor(1.0f, 0.0f, 0.0f); //it creates a vec3 for the light and sets it to be red 
float ambientK = 1.0f; //it creates a float for ambient and sets it to 1 
float diffuseK = 1.0f; //it creates a float for diffuse and sets it to 1
float specularK = 1.0f; //it creates a float for specular and sets it to 1 
float shininess = 2.0f; //it creates a float for shininess and sets it to be 2
bool renderAsPoints = false; //it creates a bool for toggling the points to be rendered 
GLuint renderAsPointsLoc;//it creates the uniform location for point rendering mode

//they are the skybox variables
unsigned int skyboxVAO, skyboxVBO;
unsigned int cubemapTexture;

//they are the crosshatching controls
bool useCrosshatch = false; //it toggles the effect
float hatchScale = 1.0f; //it is the density of the hatching lines
float hatchRoation = 0.0f; //it is the rotation angle for the hatching pattern

//they are the cell shading controls
bool useCellShading = false; //it toggles the effect 
int cellLevels = 4; //it is the number of bands 
float celThreshold = 0.1f; //it is the sharpness of the transitions of the cells
bool useOutline = true; //it toggles the cartoon-like outlines 
float outlineThinkness = 0.2f; //it is the thickness of the outlines 

//it is the framebuffer for post processing 
Framebuffer* sceneBuffer = nullptr;

//it is the mini-map framebuffer
Framebuffer* minimapBuffer = nullptr;
bool showMinimap = true;
float minimapZoom = 100.0f;

//it is the post processing mode enum
enum PostProcessMode {
    POST_NONE = 0,
    POST_CROSSHATCH = 1,
    POST_CELLSHADING = 2,
    POST_SKETCH = 3,
    POST_OILPAINT = 4,
    POST_WATERCOLOR = 5,
    POST_PIXELATION = 6,
    POST_HALFTONE = 7,
    POST_BLOOM = 8,
    POST_FILMGRAIN = 9,
    POST_MOTIONBLUR = 10,
    POST_RADIALBLUR = 11,
    POST_CRT = 12,
    POST_VHS = 13,
    POST_ASCII = 14,
    POST_DITHERING = 15,
    POST_EMBOSS = 16,
    POST_SHARPEN = 17,
    POST_COMBINED = 18
};
int postProcessMode = POST_NONE;

//it is the render mode enum
enum RenderMode {
    RENDER_NORMAL = 0,
    RENDER_XRAY = 1,
    RENDER_DISSOLVE = 2,
    RENDER_HOLOGRAM = 3
};
int renderMode = RENDER_NORMAL;

//they are the X-Ray controls
glm::vec3 xrayColor = glm::vec3(0.0f, 0.8f, 1.0f);
float rimPower = 3.0f;
float xrayTransparency = 0.3f;
float rimIntensity = 1.5f;
float innerGlow = 0.2f;

//they are the Dissolve controls
float dissolveAmount = 0.5f;
float dissolveEdgeWidth = 0.1f;
glm::vec3 dissolveEdgeColor = glm::vec3(1.0f, 0.5f, 0.0f);
float dissolveNoiseScale = 3.0f;

//they are the Hologram controls
glm::vec3 holoColor = glm::vec3(0.0f, 1.0f, 0.8f);
float scanLineFrequency = 20.0f;
float scanLineSpeed = 2.0f;
float glitchIntensity = 0.3f;
float holoRimPower = 2.0f;
float holoTransparency = 0.4f;
float flickerSpeed = 5.0f;

//they are the Sketch controls
float sketchDensity = 5.0f;
float sketchIntensity = 0.8f;
float paperTexture = 0.3f;

//they are the Oil Paint controls
int brushRadius = 3;
float oilColorLevels = 8.0f;
float oilEdgeStrength = 0.5f;

//they are the Watercolor controls
float bleedAmount = 0.5f;
float edgeDarkening = 0.3f;
float paperGrain = 0.15f;
float colorIntensity = 1.2f;

//they are the Pixelation controls
float pixelSize = 8.0f;
bool colorReduction = true;
float pixelColorLevels = 8.0f;

//they are the Bloom controls
float bloomThreshold = 0.7f;
float bloomIntensity = 1.0f;
int bloomBlurPasses = 5;

//they are the Film Grain controls
float grainIntensity = 0.15f;
float grainScale = 2.0f;

//they are the Motion Blur controls
float motionBlurStrength = 0.5f;
glm::vec2 motionBlurDirection = glm::vec2(1.0f, 0.0f);

//they are the Radial Blur controls
float radialBlurStrength = 0.3f;
glm::vec2 radialBlurCenter = glm::vec2(0.5f, 0.5f);
int radialBlurSamples = 16;

//they are the CRT controls
float crtCurvature = 2.0f;
float scanlineIntensity = 0.3f;
float scanlineCount = 300.0f;

//they are the VHS controls
float vhsGlitchIntensity = 0.5f;
float vhsColorOffset = 0.005f;
float vhsNoiseIntensity = 0.3f;

//they are the ASCII controls
float asciiCharSize = 8.0f;
bool asciiUseColor = true;

//they are the Dithering controls
float ditherScale = 1.0f;
bool orderedDither = true;

//they are the Emboss controls
float embossStrength = 1.0f;

//they are the Sharpen controls
float sharpenStrength = 1.0f;

//they are the Halftone controls
float dotSize = 10.0f;

//they are the Combined Post-Process controls
bool useCombinedEffect = true;
float cellShadingWeight = 0.4f;
float crosshatchWeight = 0.3f;
float halftoneWeight = 0.3f;

bool combUseCellShading = true;
bool combUseCrosshatch = true;
bool combUseHalftone = true;

float dotScale = 0.1f;

bool combLayerFilmGrain = false;
bool combLayerDithering = false;
bool combLayerPixelation = false;
bool combLayerSharpen = false;
bool combLayerSketch = false;
bool combLayerOilPaint = false;
bool combLayerWatercolor = false;
bool combLayerRadialBlur = false;
bool combLayerVHS = false;

//they are the traffic controls
bool showTraffic = true; //it toggles traffic visibility

//they are the performance metrics variables
float fps = 0.0f;
int frameCount = 0;
float fpsTimer = 0.0f;
float minFPS = 999.0f;
float maxFPS = 0.0f;
float avgFPS = 0.0f;
bool showPerformanceWindow = true;

//they are the city generation controls
int citySizeGrid = 8; //it is the grid size (8x8 = 64 buildings max)
float minBuildingHeight = 15.0f; //it is the minimum building height
float maxBuildingHeight = 80.0f; //it is the maximum building height
float buildingYOffset = -5.0f; //it is how far down buildings start

//they are the fog controls (exponential fog for distance-based hiding)
bool useFog = true; //it toggles fog on/off (default ON for distance hiding)
glm::vec3 fogColor = glm::vec3(0.65f, 0.7f, 0.75f); //it is a soft blue-gray fog
float fogStart = 50.0f; //it is the distance where fog starts (linear mode only)
float fogEnd = 200.0f; //it is the distance where fog is fully dense (linear mode only)
int fogType = 1; //it is 0=Linear, 1=Exponential, 2=Exponential² (use 1 or 2 for realistic fog)
float fogDensity = 0.015f; //it controls how quickly fog gets dense (higher = denser, hides distant objects)

//they are the Spider-Man animation controls
bool modelFallowsMouse = false; //it toggles the model following the mouse (rotation)
bool modelPositionFollowsMouse = false; //it toggles the model position following the mouse
glm::vec2 mouseWorldPos = glm::vec2(0.0f, 0.0f); //it stores the mouse world position
float modelTrackingSpeed = 5.0f; //it is the speed at which the model follows the mouse
float modelMoveSpeed = 2.0f; //it is the speed of the model movement
glm::vec3 currentModelPos = glm::vec3(0.0f, -1.0f, 0.0f);

// they are the Spider - Verse effect controls
bool combLayerChromaticAberration = false;
bool combLayerSpeedLines = false;
bool combLayerComicBorders = false;
bool combLayerImpactFlash = false;
bool combLayerGlitch = false;

float aberrationStrength = 0.003f;
float speedLineIntensity = 0.0f;
glm::vec2 speedCenter = glm::vec2(0.5f, 0.5f);
float borderSize = 0.02f;
float impactFlash = 0.0f;
glm::vec3 flashColor = glm::vec3(1.0f, 0.0f, 0.0f);
//float glitchIntensity = 0.0f;

//they are the impact freeze variables
bool impactFreezeActive = false;
float impactFreezeTimer = 0.0f;
const float IMPACT_FREEZE_DURATION = 0.15f;

//they are the text overlay variables
struct TextOverlay {
    std::string text;
    glm::vec2 position;
    float lifetime;
    float maxLifetime;
    glm::vec3 color;
    float scale;
};
std::vector<TextOverlay> textOverlays;

//it creates a text overlay at a position
void createTextOverlay(const std::string& text, const glm::vec2& position,
    const glm::vec3& color = glm::vec3(1.0f, 1.0f, 0.0f),
    float duration = 1.0f, float scale = 2.0f) {
    TextOverlay overlay;
    overlay.text = text;
    overlay.position = position;
    overlay.lifetime = 0.0f;
    overlay.maxLifetime = duration;
    overlay.color = color;
    overlay.scale = scale;
    textOverlays.push_back(overlay);
}




//they are the glitch transition variables
bool glitchTransitionActive = false;
float glitchTransitionTimer = 0.0f;
const float GLITCH_TRANSITION_DURATION = 0.5f;

//it is the web swing system structure
struct Web {
    glm::vec3 startPos;// it is where web starts (Spider-Man's hand)
    glm::vec3 endPos;// it is where web attaches
    float lifetime; // it is how long web has existed
    float maxLifetime; // it is when to delete web
    bool isActive; // it is if this web is currently attached
};

std::vector<Web> activeWebs;
float WEB_MAX_LIFETIME = 3.0f;  //it makes webs disappear after 3 seconds
const float WEB_SHOOT_DISTANCE = 25.0f;  //it is how far webs can reach

//they are the Web Swinging Physics variables
bool isSwinging = false;
glm::vec3 swingAnchor = glm::vec3(0.0f);  //it is where the web is attached
glm::vec3 spiderManVelocity = glm::vec3(0.0f);  //it is the current velocity
float swingLength = 0.0f;  //it is the length of the web
const float GRAVITY = -9.8f;
const float SWING_DAMPING = 0.98f;  //it is the air resistance
const float PLAYER_SWING_FORCE = 10.0f;  //it is how much control player has

//they are the Web Visual Settings
glm::vec3 webColor = glm::vec3(0.9f, 0.9f, 0.9f);
float webThickness = 0.02f;

std::vector<unsigned int> skyboxTextures;
int currentSkyboxIndex = 0;

std::vector<myLib::Model*> models;
int currentModelIndex = 0;

//it is the particle structure for web impact effects
struct Particle {
    glm::vec3 position;
    glm::vec3 velocity;
    float lifetime;
    float maxLifetime;
};

std::vector<Particle> webParticles;

//it creates web impact particles at the specified position
void createWebImpactParticles(const glm::vec3& position) {
    for (int i = 0; i < 20; i++) {
        Particle p;
        p.position = position;
        p.velocity = glm::vec3(
            (rand() % 200 - 100) / 100.0f,
            (rand() % 200 - 100) / 100.0f,
            (rand() % 200 - 100) / 100.0f
        ) * 2.0f;
        p.lifetime = 0.0f;
        p.maxLifetime = 0.5f;
        webParticles.push_back(p);
    }
}

//it creates a floor mesh with specified size and subdivisions
myLib::Mesh* createFloorMeshPtr(float size, int subdivisions) {
    myLib::MeshData data = myLib::createPlane(size, size, subdivisions);
    return new myLib::Mesh(data);
}

//it loads the skybox cube map
unsigned int loadCubemap(std::vector<std::string> faces)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    int width, height, nrChannels;
    for (unsigned int i = 0; i < faces.size(); i++)
    {
        unsigned char* data = stbi_load(faces[i].c_str(), &width, &height, &nrChannels, 0);
        if (data)
        {
            GLenum format = GL_RGB;
            if (nrChannels == 1)
                format = GL_RED;
            else if (nrChannels == 3)
                format = GL_RGB;
            else if (nrChannels == 4)
                format = GL_RGBA;

            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data
            );
            stbi_image_free(data);
            std::cout << "Loaded cubemap face " << i << ": " << faces[i] << " (" << width << "x" << height << ", " << nrChannels << " channels)" << std::endl;
        }
        else
        {
            std::cout << "Cubemap texture failed to load at path: " << faces[i] << std::endl;
            stbi_image_free(data);
        }
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return textureID;
}

//it sets up the skybox VAO/VBO
void setupSkybox(unsigned int& skyboxVAO, unsigned int& skyboxVBO)
{
    //they are the skybox vertices
    float skyboxVertices[] = {
        // positions          
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };

    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &skyboxVBO);
    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);
}

//they are the screen quad vertices for post processing 
float quadVertices[] = {
    // positions   // texCoords
    -1.0f,  1.0f,  0.0f, 1.0f,
    -1.0f, -1.0f,  0.0f, 0.0f,
     1.0f, -1.0f,  1.0f, 0.0f,

    -1.0f,  1.0f,  0.0f, 1.0f,
     1.0f, -1.0f,  1.0f, 0.0f,
     1.0f,  1.0f,  1.0f, 1.0f
};

unsigned int quadVAO, quadVBO;

//it sets up the screen quad for post-processing
void setupScreenQuad() {
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);

    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);

    //it sets the position attribute
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

    //it sets the TexCoord attribute
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glBindVertexArray(0);
}

//it renders the screen quad
void renderScreenQuad() {
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

//it draws a web line between two points
void drawWebLine(const glm::vec3& start, const glm::vec3& end, Shader& shader, const glm::mat4& view, const glm::mat4& projection) {
    //it creates line vertices
    float lineVertices[] = {
        start.x, start.y, start.z,
        end.x, end.y, end.z
    };

    static GLuint lineVAO = 0, lineVBO = 0;
    if (lineVAO == 0) {
        glGenVertexArrays(1, &lineVAO);
        glGenBuffers(1, &lineVBO);
    }

    glBindVertexArray(lineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(lineVertices), lineVertices, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //it draws the line
    shader.use();
    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);
    shader.setVec3ID("lineColor", webColor);

    glLineWidth(3.0f);
    glDrawArrays(GL_LINES, 0, 2);
    glLineWidth(1.0f);

    glBindVertexArray(0);
}

//it shoots a web from Spider-Man's position toward the mouse cursor
void shootWeb(const glm::vec3& spiderManPos, const glm::vec2& mousePos, const glm::mat4& view,
    const glm::mat4& projection, myLib::CityGenerator* city) {

    //it converts normalized device coordinates to screen coordinates
    float mouseX = mousePos.x * SCR_WIDTH * 0.5f + SCR_WIDTH * 0.5f;
    float mouseY = SCR_HEIGHT - (mousePos.y * SCR_HEIGHT * 0.5f + SCR_HEIGHT * 0.5f);  //it flips Y

    //it is the viewport for unprojection
    glm::vec4 viewport = glm::vec4(0, 0, SCR_WIDTH, SCR_HEIGHT);

    //it unprojects near and far points to create a ray
    glm::vec3 rayNear = glm::unProject(
        glm::vec3(mouseX, mouseY, 0.0f),
        view, projection, viewport
    );

    glm::vec3 rayFar = glm::unProject(
        glm::vec3(mouseX, mouseY, 1.0f),
        view, projection, viewport
    );

    //it calculates ray direction (from camera through mouse position)
    glm::vec3 rayDir = glm::normalize(rayFar - rayNear);

    //it outputs debug info
    std::cout << "Mouse Screen: (" << mouseX << ", " << mouseY << ")" << std::endl;
    std::cout << "Ray Origin: (" << rayNear.x << ", " << rayNear.y << ", " << rayNear.z << ")" << std::endl;
    std::cout << "Ray Dir: (" << rayDir.x << ", " << rayDir.y << ", " << rayDir.z << ")" << std::endl;

    //it tries to hit a building with raycast
    glm::vec3 webAttach;
    myLib::Building* hitBuilding = nullptr;

    if (city->RaycastToBuilding(rayNear, rayDir, WEB_SHOOT_DISTANCE, webAttach, &hitBuilding)) {
        std::cout << "✓ Web attached to building at: (" << webAttach.x << ", " << webAttach.y << ", " << webAttach.z << ")" << std::endl;
    }
    else {
        //it has a fallback: attach to point in space along the ray direction
        webAttach = rayNear + rayDir * WEB_SHOOT_DISTANCE;
        std::cout << "○ Web attached to air at: (" << webAttach.x << ", " << webAttach.y << ", " << webAttach.z << ")" << std::endl;
    }

    createWebImpactParticles(webAttach);

    //it creates new web
    Web newWeb;

    newWeb.startPos = spiderManPos;
    newWeb.endPos = webAttach;
    newWeb.lifetime = 0.0f;
    newWeb.maxLifetime = WEB_MAX_LIFETIME;
    newWeb.isActive = true;

    createTextOverlay("THWIP!", glm::vec2(0.5f, 0.4f),
        glm::vec3(1.0f, 1.0f, 0.0f), 0.8f, 3.0f);

    activeWebs.push_back(newWeb);

    //it starts swinging
    if (!isSwinging) {
        isSwinging = true;
        swingAnchor = webAttach;
        swingLength = glm::length(webAttach - spiderManPos);
        spiderManVelocity = glm::vec3(0.0f);
    }
}

//it updates the swing physics for Spider-Man
void updateSwingPhysics(float deltaTime, glm::vec3& spiderManPos, myLib::CityGenerator* city) {
    if (!isSwinging) return;

    //it stores previous position for collision resolution
    glm::vec3 previousPos = spiderManPos;

    //it calculates direction from anchor to Spider-Man
    glm::vec3 toSpidey = spiderManPos - swingAnchor;
    float currentLength = glm::length(toSpidey);
    glm::vec3 direction = glm::normalize(toSpidey);

    //it applies gravity
    spiderManVelocity.y += GRAVITY * deltaTime;

    //it applies velocity
    spiderManPos += spiderManVelocity * deltaTime;

    //it checks collision with buildings
    spiderManPos = city->ResolveCollision(spiderManPos, previousPos);

    //it constrains to swing length 
    glm::vec3 newToSpidey = spiderManPos - swingAnchor;
    float newLength = glm::length(newToSpidey);

    if (newLength > swingLength) {
        glm::vec3 constrainedPos = swingAnchor + glm::normalize(newToSpidey) * swingLength;

        //it checks if constrained position would cause collision
        constrainedPos = city->ResolveCollision(constrainedPos, spiderManPos);

        glm::vec3 displacement = spiderManPos - constrainedPos;
        glm::vec3 tangent = glm::normalize(glm::cross(glm::cross(direction, spiderManVelocity), direction));
        spiderManVelocity = tangent * glm::dot(spiderManVelocity, tangent);

        spiderManPos = constrainedPos;
    }

    //it applies damping
    spiderManVelocity *= SWING_DAMPING;

    //it handles player input for swing control
    glm::vec3 tangentDir = glm::normalize(glm::cross(glm::vec3(0, 1, 0), direction));

    if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_A) == GLFW_PRESS) {
        spiderManVelocity -= tangentDir * PLAYER_SWING_FORCE * deltaTime;
    }
    if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_D) == GLFW_PRESS) {
        spiderManVelocity += tangentDir * PLAYER_SWING_FORCE * deltaTime;
    }
    if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_W) == GLFW_PRESS) {
        if (swingLength > 2.0f) {
            swingLength -= 5.0f * deltaTime;
        }
    }
    if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_S) == GLFW_PRESS) {
        swingLength += 5.0f * deltaTime;
    }

    //it checks if Spider-Man hit the ground
    if (spiderManPos.y <= -1.0f) {
        spiderManPos.y = -1.0f;
        spiderManVelocity.y = 0.0f;

        //it stops swinging if hit ground
        if (spiderManVelocity.y < 0) {
            isSwinging = false;
            spiderManVelocity = glm::vec3(0.0f);
        }
    }
}

int main()
{
    //it initializes and configures glfw
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    //it creates the glfw window
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    //it registers callback functions for window events
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    //it tells GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    //it loads all OpenGL function pointers with glad
    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    //it initializes ImGUI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init();

    //it configures global opengl state
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    //it builds and compiles our shader program
    Shader lightingShader("assets/basic_lighting.vert", "assets/basic_lighting.frag");
    Shader lightCubeShader("assets/light_cube.vert", "assets/light_cube.frag");
    Shader modelShader("assets/model.vert", "assets/model.frag");

    Shader xrayShader("assets/XRay.vert", "assets/XRay.frag");
    Shader dissolveShader("assets/Dissolve.vert", "assets/Dissolve.frag");
    Shader hologramShader("assets/Hologram.vert", "assets/Hologram.frag");

    Shader postProcessSketch("assets/PostProcess.vert", "assets/PostProcess_Sketch.frag");
    Shader postProcessOilPaint("assets/PostProcess.vert", "assets/PostProcess_OilPaint.frag");
    Shader postProcessWatercolor("assets/PostProcess.vert", "assets/PostProcess_Watercolor.frag");
    Shader postProcessPixelation("assets/PostProcess.vert", "assets/PostProcess_Pixelation.frag");
    Shader postProcessHalftone("assets/PostProcess.vert", "assets/PostProcess_Halftone.frag");

    Shader postProcessBloom("assets/PostProcess.vert", "assets/PostProcess_Bloom.frag");
    Shader postProcessFilmGrain("assets/PostProcess.vert", "assets/PostProcess_FilmGrain.frag");
    Shader postProcessMotionBlur("assets/PostProcess.vert", "assets/PostProcess_MotionBlur.frag");
    Shader postProcessRadialBlur("assets/PostProcess.vert", "assets/PostProcess_RadialBlur.frag");
    Shader postProcessCRT("assets/PostProcess.vert", "assets/PostProcess_CRT.frag");
    Shader postProcessVHS("assets/PostProcess.vert", "assets/PostProcess_VHS.frag");
    Shader postProcessASCII("assets/PostProcess.vert", "assets/PostProcess_ASCII.frag");
    Shader postProcessDithering("assets/PostProcess.vert", "assets/PostProcess_Dithering.frag");
    Shader postProcessEmboss("assets/PostProcess.vert", "assets/PostProcess_Emboss.frag");
    Shader postProcessSharpen("assets/PostProcess.vert", "assets/PostProcess_Sharpen.frag");
    Shader postProcessChromaticAberration("assets/PostProcess.vert", "assets/PostProcess_ChromaticAberration.frag");
    Shader postProcessSpeedLines("assets/PostProcess.vert", "assets/PostProcess_SpeedLines.frag");
    Shader postProcessComicBorders("assets/PostProcess.vert", "assets/PostProcess_ComicBorders.frag");
    Shader postProcessImpactFlash("assets/PostProcess.vert", "assets/PostProcess_ImpactFlash.frag");
    Shader postProcessGlitch("assets/PostProcess.vert", "assets/PostProcess_Glitch.frag");

    Shader postProcessBasic("assets/PostProcess.vert", "assets/PostProcess_Basic.frag");
    Shader postProcessCrosshatch("assets/PostProcess.vert", "assets/PostProcess_Crosshatch.frag");
    Shader postProcessCell("assets/PostProcess.vert", "assets/PostProcess_CellShading.frag");
    Shader webLineShader("assets/webLine.vert", "assets/webLine.frag");

    Shader postProcessCombined("assets/PostProcess.vert", "assets/PostProcess_Combined.frag");

    //it sets up the screen quad
    setupScreenQuad();

    //it loads the models
    models.push_back(new myLib::Model("assets/models/spidermanTextured.fbx"));
    models.push_back(new myLib::Model("assets/models/JeffTexturedF.fbx"));
    models.push_back(new myLib::Model("assets/models/Robot.fbx"));
    models.push_back(new myLib::Model("assets/models/MOONN.fbx"));

    models.push_back(new myLib::Model("assets/models/BlackSpiderMan.fbx"));
    models.push_back(new myLib::Model("assets/models/IronSpidermans.fbx"));
    models.push_back(new myLib::Model("assets/models/ManSpiderF.fbx"));
    models.push_back(new myLib::Model("assets/models/ScaryJeffy.fbx"));
    models.push_back(new myLib::Model("assets/models/SpiderBot.fbx"));

    //it creates the frame buffer
    sceneBuffer = new Framebuffer(SCR_WIDTH, SCR_HEIGHT);

    //it creates the mini-map framebuffer
    minimapBuffer = new Framebuffer(300, 300);

    Shader buildingShader("assets/building.vert", "assets/building.frag");

    //it creates the city
    myLib::CityGenerator* city = new myLib::CityGenerator(8, 20); //it starts with 8x8 grid
    city->SetExclusionZone(glm::vec3(0.0f, 0.0f, 0.0f), 15.0f);
    city->SetBuildingHeightRange(15.0f, 80.0f); //it sets taller buildings (15 to 80 units)
    city->SetBuildingYOffset(-5.0f); //it lowers buildings by 5 units
    city->Generate();


    //it creates the traffic
    myLib::TrafficManager* traffic = new myLib::TrafficManager(city);

    Shader skyboxShader("assets/SkyBox.vert", "assets/SkyBox.frag");

    Texture2D texture1("assets/textures/Homer.png", GL_LINEAR, GL_CLAMP_TO_EDGE);
    Texture2D floorTexture("assets/textures/Pavement.png", GL_LINEAR, GL_REPEAT);

    setupSkybox(skyboxVAO, skyboxVBO);

    std::vector<std::string> faces = {
        "assets/SkyBox/px1.png",  //it is right
        "assets/SkyBox/nx1.png", //it is left
        "assets/SkyBox/py1.png", //it is top
        "assets/SkyBox/ny1.png", //it is bottom
        "assets/SkyBox/nz1.png", //it is front
        "assets/SkyBox/pz1.png" //it is back
    };

    std::vector<std::string> faces2 = {
        "assets/SkyBox/NightBox/px1.png",  //it is right
        "assets/SkyBox/NightBox/nx1.png", //it is left
        "assets/SkyBox/NightBox/py1.png", //it is top
        "assets/SkyBox/NightBox/ny1.png", //it is bottom
        "assets/SkyBox/NightBox/nz1.png", //it is front
        "assets/SkyBox/NightBox/pz1.png" //it is back
    };

    skyboxTextures.push_back(loadCubemap(faces));
    skyboxTextures.push_back(loadCubemap(faces2));

    //it creates the floor mesh
    myLib::Mesh* floorMesh = createFloorMeshPtr(450.0f, 50);

    //it is the render loop
    while (!glfwWindowShouldClose(window))
    {
        //it handles per-frame time logic
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;


        //it updates text overlays
        for (size_t i = 0; i < textOverlays.size(); ) {
            textOverlays[i].lifetime += deltaTime;
            if (textOverlays[i].lifetime >= textOverlays[i].maxLifetime) {
                textOverlays.erase(textOverlays.begin() + i);
            }
            else {
                textOverlays[i].position.y -= 0.1f * deltaTime;
                i++;
            }
        }

        //it updates impact freeze
        if (impactFreezeActive) {
            impactFreezeTimer -= deltaTime;
            impactFlash = 1.0f - (impactFreezeTimer / IMPACT_FREEZE_DURATION);

            if (impactFreezeTimer <= 0.0f) {
                impactFreezeActive = false;
                impactFlash = 0.0f;
            }
        }

        //it updates glitch transition
        if (glitchTransitionActive) {
            glitchTransitionTimer -= deltaTime;
            glitchIntensity = glitchTransitionTimer / GLITCH_TRANSITION_DURATION;

            if (glitchTransitionTimer <= 0.0f) {
                glitchTransitionActive = false;
                glitchIntensity = 0.0f;
            }
        }

        //it calculates speed lines based on swing velocity
        if (isSwinging) {
            float speed = glm::length(spiderManVelocity);
            speedLineIntensity = glm::clamp(speed / 20.0f, 0.0f, 0.8f);
        }
        else {
            speedLineIntensity = glm::max(0.0f, speedLineIntensity - deltaTime * 2.0f);
        }


        //it calculates FPS
        frameCount++;
        fpsTimer += deltaTime;
        if (fpsTimer >= 1.0f) {
            fps = frameCount / fpsTimer;
            if (fps < minFPS) minFPS = fps;
            if (fps > maxFPS) maxFPS = fps;
            avgFPS = avgFPS * 0.95f + fps * 0.05f;
            frameCount = 0;
            fpsTimer = 0.0f;
        }

        //it processes input
        processInput(window, city);

        //=================================================================
        //it renders the mini-map first
        //=================================================================
        if (showMinimap) {
            minimapBuffer->Bind();
            glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glm::mat4 minimapProjection = glm::ortho(
                -minimapZoom, minimapZoom,
                -minimapZoom, minimapZoom,
                0.1f, 500.0f
            );

            glm::mat4 minimapView = glm::lookAt(
                glm::vec3(cameraPos.x, 150.0f, cameraPos.z),
                glm::vec3(cameraPos.x, 0.0f, cameraPos.z),
                glm::vec3(0.0f, 0.0f, -1.0f)
            );

            buildingShader.use();
            buildingShader.setVec3ID("viewPos", glm::vec3(cameraPos.x, 150.0f, cameraPos.z));
            buildingShader.setMat4("view", minimapView);
            buildingShader.setMat4("projection", minimapProjection);

            //it disables fog for minimap (top-down view doesn't need distance hiding)
            buildingShader.setBool("useFog", false);

            city->Render(buildingShader, minimapView, minimapProjection, currentFrame);

            modelShader.use();
            modelShader.setMat4("projection", minimapProjection);
            modelShader.setMat4("view", minimapView);

            glm::mat4 spiderIndicator = glm::mat4(1.0f);
            spiderIndicator = glm::translate(spiderIndicator, currentModelPos);
            spiderIndicator = glm::scale(spiderIndicator, glm::vec3(5.0f, 20.0f, 5.0f));
            modelShader.setMat4("model", spiderIndicator);
            modelShader.setVec3ID("viewPos", glm::vec3(cameraPos.x, 150.0f, cameraPos.z));
            modelShader.setVec3ID("lightPos", lightPos);
            modelShader.setVec3ID("lightColor", glm::vec3(1.0f, 0.0f, 0.0f));
            modelShader.setBool("blinn", blinn);
            modelShader.setFloat("ambientStrength", 1.0f); //it is full ambient so it's always visible
            modelShader.setFloat("diffuseStrength", diffuseK);
            modelShader.setFloat("specularStrength", specularK);
            modelShader.setFloat("shininess", shininess);

            static myLib::Mesh* indicatorMesh = nullptr;
            if (indicatorMesh == nullptr) {
                myLib::MeshData cubeData = myLib::createCube(1.0f);
                indicatorMesh = new myLib::Mesh(cubeData);
            }
            indicatorMesh->draw(false);

            minimapBuffer->UnBind();
        }

        //it begins rendering to the framebuffer
        sceneBuffer->Bind();
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        //it creates the projection matrix
        glm::mat4 projection;
        if (isPerspective) //it checks if isPerspective is true and if it is then it sets it to be using projection viewing and if not then it sets it to use ortho projection 
        {
            projection = glm::perspective(glm::radians(fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.05f, 1000.0f);
        }
        else
        {
            float orthoSize = 10.0f;
            float aspectRatio = (float)SCR_WIDTH / (float)SCR_HEIGHT;
            projection = glm::ortho(-orthoSize * aspectRatio, orthoSize * aspectRatio, -orthoSize, orthoSize, 0.1f, 1000.0f);
        }

        //it creates the camera/view transformation
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);

        //it renders the skybox
        glDepthFunc(GL_LEQUAL);//it changes the depth function so skybox renders at max depth
        skyboxShader.use();
        skyboxShader.setInt("skybox", 0);
        //it removes the translation from view matrix so that it keeps skybox centered on camera
        glm::mat4 skyboxView = glm::mat4(glm::mat3(view));
        skyboxShader.setMat4("view", skyboxView);
        skyboxShader.setMat4("projection", projection);
        glBindVertexArray(skyboxVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTextures[currentSkyboxIndex]);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glDepthFunc(GL_LESS);

        //it determines the active shader based on render mode
        Shader* activeShader = &lightingShader;

        if (renderMode == RENDER_XRAY) {
            activeShader = &xrayShader;
        }
        else if (renderMode == RENDER_DISSOLVE) {
            activeShader = &dissolveShader;
        }
        else if (renderMode == RENDER_HOLOGRAM) {
            activeShader = &hologramShader;
        }

        activeShader->use();

        //it sets common shader uniforms
        activeShader->setVec3("objectColor", 1.0f, 0.5f, 0.31f);
        activeShader->setFloat("ambientK", ambientK);
        activeShader->setFloat("diffuseK", diffuseK);
        activeShader->setFloat("specularK", specularK);
        activeShader->setFloat("shininess", shininess);
        activeShader->setVec3ID("lightColor", lightColor);
        activeShader->setVec3ID("lightPos", lightPos);
        activeShader->setVec3ID("viewPos", cameraPos);
        activeShader->setMat4("projection", projection);
        activeShader->setMat4("view", view);

        //it sets mode-specific shader uniforms
        if (renderMode == RENDER_NORMAL) {
            lightingShader.setInt("blinn", blinn);
            lightingShader.setBool("useTexture", true);
            texture1.Bind(0);
            lightingShader.setInt("texture1", 0);
            lightingShader.setInt("shadingMode", shadingMode);
            lightingShader.setBool("useFog", useFog);
            lightingShader.setVec3ID("fogColor", fogColor);
            lightingShader.setFloat("fogStart", fogStart);
            lightingShader.setFloat("fogEnd", fogEnd);
            lightingShader.setFloat("fogDensity", fogDensity);
            lightingShader.setInt("fogType", fogType);
        }
        else if (renderMode == RENDER_XRAY) {
            xrayShader.setVec3ID("xrayColor", xrayColor);
            xrayShader.setFloat("rimPower", rimPower);
            xrayShader.setFloat("transparency", xrayTransparency);
            xrayShader.setFloat("rimIntensity", rimIntensity);
            xrayShader.setFloat("innerGlow", innerGlow);
        }
        else if (renderMode == RENDER_DISSOLVE) {
            dissolveShader.setVec3("objectColor", 1.0f, 0.5f, 0.31f);
            dissolveShader.setFloat("dissolveAmount", dissolveAmount);
            dissolveShader.setFloat("edgeWidth", dissolveEdgeWidth);
            dissolveShader.setVec3ID("edgeColor", dissolveEdgeColor);
            dissolveShader.setFloat("noiseScale", dissolveNoiseScale);
        }
        else if (renderMode == RENDER_HOLOGRAM) {
            hologramShader.setFloat("time", glfwGetTime());
            hologramShader.setVec3ID("holoColor", holoColor);
            hologramShader.setFloat("scanLineFrequency", scanLineFrequency);
            hologramShader.setFloat("scanLineSpeed", scanLineSpeed);
            hologramShader.setFloat("glitchIntensity", glitchIntensity);
            hologramShader.setFloat("rimPower", holoRimPower);
            hologramShader.setFloat("transparency", holoTransparency);
            hologramShader.setFloat("flickerSpeed", flickerSpeed);
        }

        //it draws the floor
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, -1.0f, 0.0f));
        activeShader->setMat4("model", model);
        glActiveTexture(GL_TEXTURE0);
        floorTexture.Bind();
        activeShader->setInt("_Texture", 0);
        if (renderAsPoints) {
            glPointSize(5.0f);
        }
        glm::mat3 normalMatrix = glm::mat3(glm::transpose(glm::inverse(model)));
        activeShader->setMat3("normalMatrix", normalMatrix);
        floorMesh->draw(renderAsPoints);

        //it shoots webs when left mouse button is clicked
        static bool leftMouseWasPressed = false;
        if (!ImGui::GetIO().WantCaptureMouse &&
            glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS &&
            !leftMouseWasPressed) {
            shootWeb(currentModelPos, mouseWorldPos, view, projection, city);
            leftMouseWasPressed = true;
        }
        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) {
            leftMouseWasPressed = false;
        }

        //it updates swing physics
        if (isSwinging) {
            updateSwingPhysics(deltaTime, currentModelPos, city);
        }

        //it updates and draws webs
        for (size_t i = 0; i < activeWebs.size(); ) {
            activeWebs[i].lifetime += deltaTime;

            //it removes old webs
            if (activeWebs[i].lifetime >= activeWebs[i].maxLifetime) {
                activeWebs.erase(activeWebs.begin() + i);
                continue;
            }

            //it updates start position to follow Spider-Man
            activeWebs[i].startPos = currentModelPos;

            //it draws the web
            float alpha = 1.0f - (activeWebs[i].lifetime / activeWebs[i].maxLifetime);
            webColor = glm::vec3(0.9f * alpha, 0.9f * alpha, 0.9f * alpha);
            drawWebLine(activeWebs[i].startPos, activeWebs[i].endPos, webLineShader, view, projection);

            i++;
        }

        //it draws active swing web (brighter)
        if (isSwinging) {
            webColor = glm::vec3(1.0f, 1.0f, 1.0f);
            drawWebLine(currentModelPos, swingAnchor, webLineShader, view, projection);
        }

        modelShader.use();

        //it sets view/projection transformations
        projection = glm::perspective(glm::radians(fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        modelShader.setMat4("projection", projection);
        modelShader.setMat4("view", view);

        //it sets fog uniforms for Spider-Man model
        modelShader.setBool("useFog", useFog);
        modelShader.setVec3ID("fogColor", fogColor);
        modelShader.setFloat("fogStart", fogStart);
        modelShader.setFloat("fogEnd", fogEnd);
        modelShader.setFloat("fogDensity", fogDensity);
        modelShader.setInt("fogType", fogType);

        //it checks if position following is enabled, calculates new position
        if (modelPositionFollowsMouse) {
            //it unprojects mouse position to world space at a fixed depth
            glm::vec4 viewport = glm::vec4(0, 0, SCR_WIDTH, SCR_HEIGHT);

            //it uses a ray from the camera through the mouse position
            glm::vec3 rayNear = glm::unProject(
                glm::vec3(mouseWorldPos.x * SCR_WIDTH * 0.5f + SCR_WIDTH * 0.5f,
                    mouseWorldPos.y * SCR_HEIGHT * 0.5f + SCR_HEIGHT * 0.5f,
                    0.0f),
                view, projection, viewport
            );

            glm::vec3 rayFar = glm::unProject(
                glm::vec3(mouseWorldPos.x * SCR_WIDTH * 0.5f + SCR_WIDTH * 0.5f,
                    mouseWorldPos.y * SCR_HEIGHT * 0.5f + SCR_HEIGHT * 0.5f,
                    1.0f),
                view, projection, viewport
            );

            //it calculates ray direction
            glm::vec3 rayDir = glm::normalize(rayFar - rayNear);

            //it intersects with a plane at y = -1 (where the model sits)
            float t = (-1.0f - rayNear.y) / rayDir.y;
            glm::vec3 targetPos = rayNear + rayDir * t;

            //it smoothly interpolates to target position
            currentModelPos.x = glm::mix(currentModelPos.x, targetPos.x, modelMoveSpeed * deltaTime);
            currentModelPos.z = glm::mix(currentModelPos.z, targetPos.z, modelMoveSpeed * deltaTime);
        }

        //it renders the loaded model
        model = glm::mat4(1.0f);
        model = glm::translate(model, currentModelPos);
        model = glm::scale(model, glm::vec3(1.0f, 1.0f, 1.0f));

        //it makes model rotation follow mouse
        if (modelFallowsMouse) {
            //it unprojects mouse position to world space
            glm::vec4 viewport = glm::vec4(0, 0, SCR_WIDTH, SCR_HEIGHT);
            glm::vec3 mouseWorld = glm::unProject(
                glm::vec3(mouseWorldPos.x * SCR_WIDTH * 0.5f + SCR_WIDTH * 0.5f,
                    mouseWorldPos.y * SCR_HEIGHT * 0.5f + SCR_HEIGHT * 0.5f,
                    0.5f),
                view, projection, viewport
            );

            //it calculates angle to rotate towards mouse
            glm::vec3 direction = glm::normalize(mouseWorld - currentModelPos);
            float targetAngle = atan2(direction.x, direction.z);

            //it applies rotation (smooth following)
            model = glm::translate(model, glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::rotate(model, targetAngle, glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::translate(model, glm::vec3(0.0f, 0.1f, 0.0f));
        }

        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(-1.0f, 0.0f, 0.0f));
        modelShader.setMat4("model", model);

        modelShader.setBool("blinn", blinn);
        modelShader.setFloat("ambientStrength", ambientK);
        modelShader.setFloat("diffuseStrength", diffuseK);
        modelShader.setFloat("specularStrength", specularK);
        modelShader.setFloat("shininess", shininess);
        modelShader.setVec3ID("lightColor", lightColor);
        modelShader.setVec3ID("lightPos", lightPos);
        modelShader.setVec3ID("viewPos", cameraPos);

        models[currentModelIndex]->Draw(modelShader);

        //it renders the city buildings
        buildingShader.use();
        buildingShader.setVec3ID("viewPos", cameraPos);

        //it sets fog uniforms for buildings (exponential fog hides distant buildings)
        buildingShader.setBool("useFog", useFog);
        buildingShader.setVec3ID("fogColor", fogColor);
        buildingShader.setFloat("fogStart", fogStart);
        buildingShader.setFloat("fogEnd", fogEnd);
        buildingShader.setFloat("fogDensity", fogDensity);
        buildingShader.setInt("fogType", fogType);

        city->Render(buildingShader, view, projection, currentFrame);

        //it updates traffic
        traffic->Update(deltaTime);

        //it sets up shaders for traffic
        modelShader.use();
        modelShader.setVec3ID("viewPos", cameraPos);
        modelShader.setVec3ID("lightPos", lightPos);
        modelShader.setVec3ID("lightColor", lightColor);
        modelShader.setMat4("projection", projection);
        modelShader.setMat4("view", view);
        modelShader.setBool("blinn", blinn);
        modelShader.setFloat("ambientStrength", ambientK);
        modelShader.setFloat("diffuseStrength", diffuseK);
        modelShader.setFloat("specularStrength", specularK);
        modelShader.setFloat("shininess", shininess);

        modelShader.setInt("windowRows", 10);
        modelShader.setInt("windowCols", 4);
        modelShader.setFloat("time", currentFrame);

        //it sets fog uniforms for traffic
        modelShader.setBool("useFog", useFog);
        modelShader.setVec3ID("fogColor", fogColor);
        modelShader.setFloat("fogStart", fogStart);
        modelShader.setFloat("fogEnd", fogEnd);
        modelShader.setFloat("fogDensity", fogDensity);
        modelShader.setInt("fogType", fogType);

        //it sets up dissolve shader
        dissolveShader.use();
        dissolveShader.setVec3ID("viewPos", cameraPos);
        dissolveShader.setVec3ID("lightPos", lightPos);
        dissolveShader.setVec3ID("lightColor", lightColor);
        dissolveShader.setMat4("projection", projection);
        dissolveShader.setMat4("view", view);
        dissolveShader.setVec3("objectColor", 1.0f, 0.5f, 0.31f);

        //it sets fog uniforms for dissolve shader
        dissolveShader.setBool("useFog", useFog);
        dissolveShader.setVec3ID("fogColor", fogColor);
        dissolveShader.setFloat("fogStart", fogStart);
        dissolveShader.setFloat("fogEnd", fogEnd);
        dissolveShader.setFloat("fogDensity", fogDensity);
        dissolveShader.setInt("fogType", fogType);

        //it renders traffic with dissolve animation
        traffic->RenderWithDissolve(modelShader, dissolveShader);

        //it unbinds the framebuffer and renders to screen with post-processing
        sceneBuffer->UnBind();
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glDisable(GL_DEPTH_TEST);

        Shader* postShader = nullptr;

        if (postProcessMode == POST_CROSSHATCH) {
            postShader = &postProcessCrosshatch;
            postShader->use();
            postShader->setFloat("hatchScale", hatchScale);
            postShader->setFloat("hatchRotation", hatchRoation);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_CELLSHADING) {
            postShader = &postProcessCell;
            postShader->use();
            postShader->setInt("celLevels", cellLevels);
            postShader->setFloat("celThreshold", celThreshold);
            postShader->setBool("useOutline", useOutline);
            postShader->setFloat("outlineThickness", outlineThinkness);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_SKETCH) {
            postShader = &postProcessSketch;
            postShader->use();
            postShader->setFloat("sketchDensity", sketchDensity);
            postShader->setFloat("sketchIntensity", sketchIntensity);
            postShader->setFloat("paperTexture", paperTexture);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_OILPAINT) {
            postShader = &postProcessOilPaint;
            postShader->use();
            postShader->setInt("brushRadius", brushRadius);
            postShader->setFloat("colorLevels", oilColorLevels);
            postShader->setFloat("edgeStrength", oilEdgeStrength);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_WATERCOLOR) {
            postShader = &postProcessWatercolor;
            postShader->use();
            postShader->setFloat("bleedAmount", bleedAmount);
            postShader->setFloat("edgeDarkening", edgeDarkening);
            postShader->setFloat("paperGrain", paperGrain);
            postShader->setFloat("colorIntensity", colorIntensity);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_PIXELATION) {
            postShader = &postProcessPixelation;
            postShader->use();
            postShader->setFloat("pixelSize", pixelSize);
            postShader->setBool("colorReduction", colorReduction);
            postShader->setFloat("colorLevels", pixelColorLevels);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_HALFTONE) {
            postShader = &postProcessHalftone;
            postShader->use();
            postShader->setFloat("dotScale", dotSize);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_BLOOM) {
            postShader = &postProcessBloom;
            postShader->use();
            postShader->setFloat("threshold", bloomThreshold);
            postShader->setFloat("intensity", bloomIntensity);
            postShader->setInt("blurPasses", bloomBlurPasses);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_FILMGRAIN) {
            postShader = &postProcessFilmGrain;
            postShader->use();
            postShader->setFloat("time", glfwGetTime());
            postShader->setFloat("grainIntensity", grainIntensity);
            postShader->setFloat("grainScale", grainScale);
        }
        else if (postProcessMode == POST_MOTIONBLUR) {
            postShader = &postProcessMotionBlur;
            postShader->use();
            postShader->setFloat("blurStrength", motionBlurStrength);
            postShader->setVec2ID("blurDirection", motionBlurDirection);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_RADIALBLUR) {
            postShader = &postProcessRadialBlur;
            postShader->use();
            postShader->setFloat("blurStrength", radialBlurStrength);
            postShader->setVec2ID("center", radialBlurCenter);
            postShader->setInt("samples", radialBlurSamples);
        }
        else if (postProcessMode == POST_CRT) {
            postShader = &postProcessCRT;
            postShader->use();
            postShader->setFloat("curvature", crtCurvature);
            postShader->setFloat("scanlineIntensity", scanlineIntensity);
            postShader->setFloat("scanlineCount", scanlineCount);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_VHS) {
            postShader = &postProcessVHS;
            postShader->use();
            postShader->setFloat("time", glfwGetTime());
            postShader->setFloat("glitchIntensity", vhsGlitchIntensity);
            postShader->setFloat("colorOffset", vhsColorOffset);
            postShader->setFloat("noiseIntensity", vhsNoiseIntensity);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_ASCII) {
            postShader = &postProcessASCII;
            postShader->use();
            postShader->setFloat("charSize", asciiCharSize);
            postShader->setBool("useColor", asciiUseColor);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_DITHERING) {
            postShader = &postProcessDithering;
            postShader->use();
            postShader->setFloat("ditherScale", ditherScale);
            postShader->setBool("ordered", orderedDither);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_EMBOSS) {
            postShader = &postProcessEmboss;
            postShader->use();
            postShader->setFloat("strength", embossStrength);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_SHARPEN) {
            postShader = &postProcessSharpen;
            postShader->use();
            postShader->setFloat("strength", sharpenStrength);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_COMBINED) {
            postShader = &postProcessCombined;
            postShader->use();

            //it sets texture uniforms
            postShader->setInt("screenTexture", 0);
            postShader->setInt("depthTexture", 1);
            postShader->setVec2("resolution",
                static_cast<float>(SCR_WIDTH),
                static_cast<float>(SCR_HEIGHT));
            postShader->setFloat("time", glfwGetTime());

            //it sets base effect toggles
            postShader->setBool("useCellShading", combUseCellShading);
            postShader->setBool("useCrosshatch", combUseCrosshatch);
            postShader->setBool("useHalftone", combUseHalftone);

            //it sets blend weights
            postShader->setFloat("cellShadingWeight", cellShadingWeight);
            postShader->setFloat("crosshatchWeight", crosshatchWeight);
            postShader->setFloat("halftoneWeight", halftoneWeight);

            //it sets Cell Shading parameters
            postShader->setInt("celLevels", cellLevels);
            postShader->setFloat("celThreshold", celThreshold);
            postShader->setBool("useOutline", useOutline);
            postShader->setFloat("outlineThickness", outlineThinkness);

            //it sets Crosshatch parameters
            postShader->setFloat("hatchScale", hatchScale);
            postShader->setFloat("hatchRotation", hatchRoation);

            //it sets Halftone parameters
            postShader->setFloat("dotScale", dotScale);

            //it sets Layered effects toggles
            postShader->setBool("layerFilmGrain", combLayerFilmGrain);
            postShader->setBool("layerDithering", combLayerDithering);
            postShader->setBool("layerPixelation", combLayerPixelation);
            postShader->setBool("layerSharpen", combLayerSharpen);
            postShader->setBool("layerSketch", combLayerSketch);
            postShader->setBool("layerOilPaint", combLayerOilPaint);
            postShader->setBool("layerWatercolor", combLayerWatercolor);
            postShader->setBool("layerRadialBlur", combLayerRadialBlur);
            postShader->setBool("layerVHS", combLayerVHS);

            //it sets Layered effects parameters
            postShader->setFloat("grainIntensity", grainIntensity);
            postShader->setFloat("grainScale", grainScale);
            postShader->setFloat("ditherScale", ditherScale);
            postShader->setBool("ordered", orderedDither);
            postShader->setFloat("pixelSize", pixelSize);
            postShader->setBool("colorReduction", colorReduction);
            postShader->setFloat("colorLevels", pixelColorLevels);
            postShader->setFloat("sharpenStrength", sharpenStrength);
            postShader->setFloat("sketchDensity", sketchDensity);
            postShader->setFloat("sketchIntensity", sketchIntensity);
            postShader->setFloat("paperTexture", paperTexture);
            postShader->setInt("brushRadius", brushRadius);
            postShader->setFloat("oilColorLevels", oilColorLevels);
            postShader->setFloat("oilEdgeStrength", oilEdgeStrength);
            postShader->setFloat("bleedAmount", bleedAmount);
            postShader->setFloat("edgeDarkening", edgeDarkening);
            postShader->setFloat("paperGrain", paperGrain);
            postShader->setFloat("colorIntensity", colorIntensity);
            postShader->setFloat("radialBlurStrength", radialBlurStrength);
            postShader->setVec2ID("radialBlurCenter", radialBlurCenter);
            postShader->setInt("radialBlurSamples", radialBlurSamples);
            postShader->setFloat("vhsGlitchIntensity", vhsGlitchIntensity);
            postShader->setFloat("vhsColorOffset", vhsColorOffset);
            postShader->setFloat("vhsNoiseIntensity", vhsNoiseIntensity);
            //it sets Spider-Verse effect toggles
            postShader->setBool("layerChromaticAberration", combLayerChromaticAberration);
            postShader->setBool("layerSpeedLines", combLayerSpeedLines);
            postShader->setBool("layerComicBorders", combLayerComicBorders);
            postShader->setBool("layerImpactFlash", combLayerImpactFlash);
            postShader->setBool("layerGlitch", combLayerGlitch);

            //it sets Spider-Verse effect parameters
            postShader->setFloat("aberrationStrength", aberrationStrength);
            postShader->setFloat("speedLineIntensity", speedLineIntensity);
            postShader->setVec2ID("speedCenter", speedCenter);
            postShader->setFloat("borderSize", borderSize);
            postShader->setFloat("impactFlash", impactFlash);
            postShader->setVec3ID("flashColor", flashColor);
            postShader->setFloat("glitchIntensity", glitchIntensity);
        }
        else {
            postShader = &postProcessBasic;
            postShader->use();
        }

        postShader->setInt("screenTexture", 0);
        postShader->setInt("depthTexture", 1);

        sceneBuffer->BindColorTexture(0);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, sceneBuffer->GetDepthTexture());

        renderScreenQuad();

        glEnable(GL_DEPTH_TEST);

        //it starts drawing ImGUI
        ImGui_ImplGlfw_NewFrame();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();

        //it creates the settings window
        ImGui::Begin("Settings");

        if (ImGui::CollapsingHeader("Lighting Controls", ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::DragFloat3("Light Position", &lightPos.x, 0.1f);
            ImGui::ColorEdit3("Light Color", &lightColor.r);
            ImGui::SliderFloat("Ambient K", &ambientK, 0.0f, 1.0f);
            ImGui::SliderFloat("DiffuseK", &diffuseK, 0.0f, 1.0f);
            ImGui::SliderFloat("SpecularK", &specularK, 0.0f, 1.0f);
            ImGui::SliderFloat("Shininess", &shininess, 2.0f, 1024.0f);
            ImGui::Text("Press B to toggle on and off Blinn-Phong");
        }

        if (ImGui::CollapsingHeader("Camera Controls")) {
            ImGui::BulletText("Right click to move camera");
            ImGui::BulletText("WASD: Move camera");
            ImGui::BulletText("Q/E: Move up/down");
            ImGui::BulletText("Shift: Speed boost");
            ImGui::BulletText("P: Toggle perspective/orthographic");
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Render Mode")) {
            const char* renderModes[] = { "Normal", "X-Ray", "Dissolve", "Hologram" };
            ImGui::Combo("Render Mode", &renderMode, renderModes, 4);

            if (renderMode == RENDER_XRAY) {
                ImGui::ColorEdit3("X-Ray Color", &xrayColor.r);
                ImGui::SliderFloat("Rim Power", &rimPower, 1.0f, 10.0f);
                ImGui::SliderFloat("Transparency", &xrayTransparency, 0.0f, 1.0f);
                ImGui::SliderFloat("Rim Intensity", &rimIntensity, 0.0f, 3.0f);
                ImGui::SliderFloat("Inner Glow", &innerGlow, 0.0f, 1.0f);
            }
            else if (renderMode == RENDER_DISSOLVE) {
                ImGui::SliderFloat("Dissolve Amount", &dissolveAmount, 0.0f, 1.0f);
                ImGui::SliderFloat("Edge Width", &dissolveEdgeWidth, 0.01f, 0.3f);
                ImGui::ColorEdit3("Edge Color", &dissolveEdgeColor.r);
                ImGui::SliderFloat("Noise Scale", &dissolveNoiseScale, 1.0f, 10.0f);
            }
            else if (renderMode == RENDER_HOLOGRAM) {
                ImGui::ColorEdit3("Holo Color", &holoColor.r);
                ImGui::SliderFloat("Scan Frequency", &scanLineFrequency, 5.0f, 50.0f);
                ImGui::SliderFloat("Scan Speed", &scanLineSpeed, 0.5f, 5.0f);
                ImGui::SliderFloat("Glitch Intensity", &glitchIntensity, 0.0f, 1.0f);
                ImGui::SliderFloat("Holo Rim Power", &holoRimPower, 1.0f, 5.0f);
                ImGui::SliderFloat("Holo Transparency", &holoTransparency, 0.0f, 1.0f);
                ImGui::SliderFloat("Flicker Speed", &flickerSpeed, 1.0f, 10.0f);
            }
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Post-Processing Effects")) {
            const char* postModes[] = { "None", "Crosshatch", "Cell Shading", "Sketch", "Oil Paint", "Watercolor", "Pixelation", "Halftone", "Bloom", "Film Grain",
        "Motion Blur", "Radial Blur", "CRT", "VHS", "ASCII Art", "Dithering", "Emboss", "Sharpen", "Combined" };
            ImGui::Combo("Post-Process Mode", &postProcessMode, postModes, 19);

            if (postProcessMode == POST_CROSSHATCH) {
                ImGui::SliderFloat("Hatch Density", &hatchScale, 0.1f, 25.0f);
                ImGui::SliderFloat("Hatch Rotation", &hatchRoation, 0.0f, 100.0f);
            }
            else if (postProcessMode == POST_CELLSHADING) {
                ImGui::SliderInt("Color Bands", &cellLevels, 2, 8);
                ImGui::SliderFloat("Threshold", &celThreshold, 0.0f, 0.5f);
                ImGui::Checkbox("Enable Outlines", &useOutline);
                if (useOutline) {
                    ImGui::SliderFloat("Outline Thickness", &outlineThinkness, 0.05f, 0.7f);
                }
            }
            else if (postProcessMode == POST_SKETCH) {
                ImGui::SliderFloat("Sketch Density", &sketchDensity, 1.0f, 20.0f);
                ImGui::SliderFloat("Sketch Intensity", &sketchIntensity, 0.1f, 2.0f);
                ImGui::SliderFloat("Paper Texture", &paperTexture, 0.0f, 1.0f);
            }
            else if (postProcessMode == POST_OILPAINT) {
                ImGui::SliderInt("Brush Radius", &brushRadius, 1, 8);
                ImGui::SliderFloat("Color Levels", &oilColorLevels, 2.0f, 16.0f);
                ImGui::SliderFloat("Edge Strength", &oilEdgeStrength, 0.0f, 1.0f);
            }
            else if (postProcessMode == POST_WATERCOLOR) {
                ImGui::SliderFloat("Bleed Amount", &bleedAmount, 0.0f, 2.0f);
                ImGui::SliderFloat("Edge Darkening", &edgeDarkening, 0.0f, 1.0f);
                ImGui::SliderFloat("Paper Grain", &paperGrain, 0.0f, 0.5f);
                ImGui::SliderFloat("Color Intensity", &colorIntensity, 0.5f, 2.0f);
            }
            else if (postProcessMode == POST_PIXELATION) {
                ImGui::SliderFloat("Pixel Size", &pixelSize, 2.0f, 32.0f);
                ImGui::Checkbox("Color Reduction", &colorReduction);
                if (colorReduction) {
                    ImGui::SliderFloat("Color Levels", &pixelColorLevels, 2.0f, 32.0f);
                }
            }
            else if (postProcessMode == POST_HALFTONE) {
                ImGui::SliderFloat("Dot Scale", &dotSize, 3.0f, 100.0f);
            }
            else if (postProcessMode == POST_BLOOM) {
                ImGui::SliderFloat("Threshold", &bloomThreshold, 0.0f, 1.0f);
                ImGui::SliderFloat("Intensity", &bloomIntensity, 0.0f, 3.0f);
                ImGui::SliderInt("Blur Passes", &bloomBlurPasses, 1, 10);
            }
            else if (postProcessMode == POST_FILMGRAIN) {
                ImGui::SliderFloat("Grain Intensity", &grainIntensity, 0.0f, 1.0f);
                ImGui::SliderFloat("Grain Scale", &grainScale, 0.5f, 5.0f);
            }
            else if (postProcessMode == POST_MOTIONBLUR) {
                ImGui::SliderFloat("Blur Strength", &motionBlurStrength, 0.0f, 1.0f);
                ImGui::SliderFloat2("Blur Direction", &motionBlurDirection.x, -1.0f, 1.0f);
            }
            else if (postProcessMode == POST_RADIALBLUR) {
                ImGui::SliderFloat("Blur Strength", &radialBlurStrength, 0.0f, 1.0f);
                ImGui::SliderFloat2("Center", &radialBlurCenter.x, 0.0f, 1.0f);
                ImGui::SliderInt("Samples", &radialBlurSamples, 4, 32);
            }
            else if (postProcessMode == POST_CRT) {
                ImGui::SliderFloat("Curvature", &crtCurvature, 0.0f, 5.0f);
                ImGui::SliderFloat("Scanline Intensity", &scanlineIntensity, 0.0f, 1.0f);
                ImGui::SliderFloat("Scanline Count", &scanlineCount, 100.0f, 1000.0f);
            }
            else if (postProcessMode == POST_VHS) {
                ImGui::SliderFloat("Glitch Intensity", &vhsGlitchIntensity, 0.0f, 1.0f);
                ImGui::SliderFloat("Color Offset", &vhsColorOffset, 0.0f, 0.02f);
                ImGui::SliderFloat("Noise Intensity", &vhsNoiseIntensity, 0.0f, 1.0f);
            }
            else if (postProcessMode == POST_ASCII) {
                ImGui::SliderFloat("Character Size", &asciiCharSize, 4.0f, 16.0f);
                ImGui::Checkbox("Use Color", &asciiUseColor);
            }
            else if (postProcessMode == POST_DITHERING) {
                ImGui::SliderFloat("Dither Scale", &ditherScale, 0.5f, 3.0f);
                ImGui::Checkbox("Ordered Dither", &orderedDither);
            }
            else if (postProcessMode == POST_EMBOSS) {
                ImGui::SliderFloat("Emboss Strength", &embossStrength, 0.0f, 3.0f);
            }
            else if (postProcessMode == POST_SHARPEN) {
                ImGui::SliderFloat("Sharpen Strength", &sharpenStrength, 0.0f, 3.0f);
            }
            else if (postProcessMode == POST_COMBINED) {
                ImGui::Text("Combined Effects");
                ImGui::Separator();

                //it shows master toggles
                ImGui::Text("Enable Effects:");
                ImGui::Checkbox("Cell Shading##comb", &combUseCellShading);
                ImGui::Checkbox("Crosshatch##comb", &combUseCrosshatch);
                ImGui::Checkbox("Halftone##comb", &combUseHalftone);
                ImGui::Separator();

                //it shows blend weights
                ImGui::Text("Blend Weights:");
                ImGui::SliderFloat("Cell Weight", &cellShadingWeight, 0.0f, 1.0f);
                ImGui::SliderFloat("Cross Weight", &crosshatchWeight, 0.0f, 1.0f);
                ImGui::SliderFloat("Half Weight", &halftoneWeight, 0.0f, 1.0f);

                //it normalizes the weights
                if (ImGui::Button("Normalize Weights")) {
                    float total = cellShadingWeight + crosshatchWeight + halftoneWeight;
                    if (total > 0.0f) {
                        cellShadingWeight /= total;
                        crosshatchWeight /= total;
                        halftoneWeight /= total;
                    }
                }
                ImGui::Separator();

                //it shows Cell Shading controls
                if (combUseCellShading) {
                    ImGui::Text("Cell Shading:");
                    ImGui::SliderInt("Cel Levels##comb", &cellLevels, 2, 10);
                    ImGui::SliderFloat("Cel Threshold##comb", &celThreshold, 0.0f, 0.5f);
                    ImGui::Checkbox("Use Outline##comb", &useOutline);
                    if (useOutline) {
                        ImGui::SliderFloat("Outline Thickness##comb", &outlineThinkness, 0.01f, 1.0f);
                    }
                }

                //it shows Crosshatch controls
                if (combUseCrosshatch) {
                    ImGui::Separator();
                    ImGui::Text("Crosshatch:");
                    ImGui::SliderFloat("Hatch Scale##comb", &hatchScale, 0.1f, 5.0f);
                    ImGui::SliderFloat("Hatch Rotation##comb", &hatchRoation, -180.0f, 180.0f);
                }

                //it shows Halftone controls
                if (combUseHalftone) {
                    ImGui::Separator();
                    ImGui::Text("Halftone:");
                    ImGui::SliderFloat("Dot Scale##comb", &dotScale, 0.01f, 1.0f);
                }

                //it shows preset buttons
                ImGui::Separator();
                ImGui::Text("Presets:");
                if (ImGui::Button("Comic Book")) {
                    combUseCellShading = true;
                    combUseCrosshatch = true;
                    combUseHalftone = false;
                    cellShadingWeight = 0.6f;
                    crosshatchWeight = 0.4f;
                    halftoneWeight = 0.0f;
                    useOutline = true;
                    outlineThinkness = 0.3f;
                }
                ImGui::SameLine();
                if (ImGui::Button("Newspaper")) {
                    combUseCellShading = false;
                    combUseCrosshatch = true;
                    combUseHalftone = true;
                    cellShadingWeight = 0.0f;
                    crosshatchWeight = 0.5f;
                    halftoneWeight = 0.5f;
                    dotScale = 0.15f;
                }
                ImGui::SameLine();
                if (ImGui::Button("All Effects")) {
                    combUseCellShading = true;
                    combUseCrosshatch = true;
                    combUseHalftone = true;
                    cellShadingWeight = 0.33f;
                    crosshatchWeight = 0.33f;
                    halftoneWeight = 0.34f;
                }
                ImGui::Separator();
                ImGui::Separator();
                ImGui::Text("--- Layer Additional Effects ---");
                ImGui::Text("(Applied on top of combined base)");
                ImGui::Separator();

                //it shows Film Grain layer
                ImGui::Checkbox("Layer Film Grain", &combLayerFilmGrain);
                if (combLayerFilmGrain) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Grain Intensity##layer", &grainIntensity, 0.0f, 1.0f);
                    ImGui::SliderFloat("Grain Scale##layer", &grainScale, 0.5f, 5.0f);
                    ImGui::Unindent();
                }

                //it shows Dithering layer
                ImGui::Checkbox("Layer Dithering", &combLayerDithering);
                if (combLayerDithering) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Dither Scale##layer", &ditherScale, 0.5f, 3.0f);
                    ImGui::Checkbox("Ordered Dither##layer", &orderedDither);
                    ImGui::Unindent();
                }

                //it shows Pixelation layer
                ImGui::Checkbox("Layer Pixelation", &combLayerPixelation);
                if (combLayerPixelation) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Pixel Size##layer", &pixelSize, 2.0f, 32.0f);
                    ImGui::Checkbox("Color Reduction##layer", &colorReduction);
                    if (colorReduction) {
                        ImGui::SliderFloat("Color Levels##layer", &pixelColorLevels, 2.0f, 32.0f);
                    }
                    ImGui::Unindent();
                }

                //it shows Sharpen layer
                ImGui::Checkbox("Layer Sharpen", &combLayerSharpen);
                if (combLayerSharpen) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Sharpen Strength##layer", &sharpenStrength, 0.0f, 3.0f);
                    ImGui::Unindent();
                }

                //it shows Sketch layer
                ImGui::Checkbox("Layer Sketch", &combLayerSketch);
                if (combLayerSketch) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Sketch Density##layer", &sketchDensity, 1.0f, 20.0f);
                    ImGui::SliderFloat("Sketch Intensity##layer", &sketchIntensity, 0.1f, 2.0f);
                    ImGui::SliderFloat("Paper Texture##layer", &paperTexture, 0.0f, 1.0f);
                    ImGui::Unindent();
                }

                //it shows Oil Paint layer
                ImGui::Checkbox("Layer Oil Paint", &combLayerOilPaint);
                if (combLayerOilPaint) {
                    ImGui::Indent();
                    ImGui::SliderInt("Brush Radius##layer", &brushRadius, 1, 8);
                    ImGui::SliderFloat("Color Levels##oillayer", &oilColorLevels, 2.0f, 16.0f);
                    ImGui::SliderFloat("Edge Strength##layer", &oilEdgeStrength, 0.0f, 1.0f);
                    ImGui::Unindent();
                }

                //it shows Watercolor layer
                ImGui::Checkbox("Layer Watercolor", &combLayerWatercolor);
                if (combLayerWatercolor) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Bleed Amount##layer", &bleedAmount, 0.0f, 2.0f);
                    ImGui::SliderFloat("Edge Darkening##layer", &edgeDarkening, 0.0f, 1.0f);
                    ImGui::SliderFloat("Paper Grain##layer", &paperGrain, 0.0f, 0.5f);
                    ImGui::SliderFloat("Color Intensity##layer", &colorIntensity, 0.5f, 2.0f);
                    ImGui::Unindent();
                }

                //it shows Radial Blur layer
                ImGui::Checkbox("Layer Radial Blur", &combLayerRadialBlur);
                if (combLayerRadialBlur) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Blur Strength##layer", &radialBlurStrength, 0.0f, 1.0f);
                    ImGui::SliderFloat2("Center##layer", &radialBlurCenter.x, 0.0f, 1.0f);
                    ImGui::SliderInt("Samples##layer", &radialBlurSamples, 4, 32);
                    ImGui::Unindent();
                }

                //it shows VHS layer
                ImGui::Checkbox("Layer VHS Effect", &combLayerVHS);
                if (combLayerVHS) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Glitch Intensity##layer", &vhsGlitchIntensity, 0.0f, 1.0f);
                    ImGui::SliderFloat("Color Offset##layer", &vhsColorOffset, 0.0f, 0.02f);
                    ImGui::SliderFloat("Noise Intensity##layer", &vhsNoiseIntensity, 0.0f, 1.0f);
                    ImGui::Unindent();
                }
                ImGui::Separator();
                ImGui::Text("--- Spider-Verse Effects ---");
                ImGui::Separator();

                ImGui::Checkbox("Layer Chromatic Aberration", &combLayerChromaticAberration);
                if (combLayerChromaticAberration) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Aberration Strength##layer", &aberrationStrength, 0.0f, 0.01f);
                    ImGui::Unindent();
                }

                ImGui::Checkbox("Layer Speed Lines", &combLayerSpeedLines);
                if (combLayerSpeedLines) {
                    ImGui::Indent();
                    ImGui::Text("Speed Line Intensity: %.2f (auto)", speedLineIntensity);
                    ImGui::Text("Increases with swing speed");
                    ImGui::Unindent();
                }

                ImGui::Checkbox("Layer Comic Borders", &combLayerComicBorders);
                if (combLayerComicBorders) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Border Size##layer", &borderSize, 0.01f, 0.1f);
                    ImGui::Unindent();
                }

                ImGui::Checkbox("Layer Impact Flash", &combLayerImpactFlash);
                if (combLayerImpactFlash) {
                    ImGui::Indent();
                    ImGui::Text("Flash Intensity: %.2f (auto)", impactFlash);
                    ImGui::ColorEdit3("Flash Color##layer", &flashColor.r);
                    ImGui::Text("Triggers when hitting buildings");
                    ImGui::Unindent();
                }

                ImGui::Checkbox("Layer Glitch", &combLayerGlitch);
                if (combLayerGlitch) {
                    ImGui::Indent();
                    ImGui::Text("Glitch Intensity: %.2f (auto)", glitchIntensity);
                    if (ImGui::Button("Trigger Glitch Transition")) {
                        glitchTransitionActive = true;
                        glitchTransitionTimer = GLITCH_TRANSITION_DURATION;
                    }
                    ImGui::Unindent();
                }

                ImGui::Separator();
                ImGui::Text("Spider-Verse Preset Buttons:");

                if (ImGui::Button("Full Spider-Verse")) {
                    combLayerChromaticAberration = true;
                    combLayerSpeedLines = true;
                    combLayerComicBorders = true;
                    combLayerImpactFlash = true;
                    combLayerGlitch = false;
                    combUseCellShading = true;
                    combUseCrosshatch = false;
                    combUseHalftone = true;
                    aberrationStrength = 0.005f;
                    borderSize = 0.025f;
                }

                ImGui::SameLine();
                if (ImGui::Button("Subtle Spider-Verse")) {
                    combLayerChromaticAberration = true;
                    combLayerSpeedLines = false;
                    combLayerComicBorders = true;
                    combLayerImpactFlash = true;
                    combLayerGlitch = false;
                    aberrationStrength = 0.002f;
                    borderSize = 0.015f;
                }

                ImGui::SameLine();
                if (ImGui::Button("Glitch Dimension")) {
                    combLayerChromaticAberration = true;
                    combLayerSpeedLines = false;
                    combLayerComicBorders = false;
                    combLayerImpactFlash = false;
                    combLayerGlitch = true;
                    glitchTransitionActive = true;
                    glitchTransitionTimer = GLITCH_TRANSITION_DURATION * 2.0f;
                }
            }
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Model Controls")) {
            ImGui::Checkbox("Model Rotation Follows Mouse", &modelFallowsMouse);
            if (modelFallowsMouse) {
                ImGui::SliderFloat("Rotation Speed", &modelTrackingSpeed, 0.1f, 20.0f);
            }
            ImGui::Checkbox("Model Position Follows Mouse", &modelPositionFollowsMouse);
            if (modelPositionFollowsMouse) {
                ImGui::SliderFloat("Move Speed", &modelMoveSpeed, 0.1f, 10.0f);
            }
            ImGui::Text("Press M to toggle mouse rotation");
            ImGui::Text("Press N to toggle mouse position");
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Web-Slinging System")) {
            ImGui::Text("Web-Slinging Controls");
            ImGui::Text("Left Click: Shoot Web");
            ImGui::Text("SPACE: Release Web");
            ImGui::Text("W/S: Pull In/Let Out Rope");
            ImGui::Text("A/D: Swing Left/Right");
            if (isSwinging) {
                ImGui::Text("STATUS: SWINGING!");
                ImGui::Text("Swing Length: %.2f", swingLength);
                ImGui::Text("Velocity: (%.2f, %.2f, %.2f)",
                    spiderManVelocity.x, spiderManVelocity.y, spiderManVelocity.z);
            }
            else {
                ImGui::Text("STATUS: Free Movement");
            }
            ImGui::ColorEdit3("Web Color", &webColor.r);
            ImGui::SliderFloat("Web Lifetime", &WEB_MAX_LIFETIME, 1.0f, 10.0f);
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Environment")) {
            ImGui::Text("Skybox Controls");
            const char* skyboxNames[] = { "Day", "Night" };
            ImGui::Combo("Skybox Texture", &currentSkyboxIndex, skyboxNames, skyboxTextures.size());

            ImGui::Separator();
            ImGui::Text("Model Controls");
            const char* modelNames[] = { "Spider-Man", "Jeff", "Spider-Bot", "MOON", "BlackSpiderman",
                                         "IronSpider", "ManSpider", "SpookyJeff", "Spidermech" };
            if (ImGui::Combo("Select Model", &currentModelIndex, modelNames, models.size())) {
                currentModelPos = glm::vec3(0.0f, -1.0f, 0.0f);
            }

            ImGui::Separator();
            ImGui::Text("=== City Generation Controls ===");
            ImGui::Separator();

            //it shows city size control
            if (ImGui::SliderInt("City Grid Size", &citySizeGrid, 3, 15)) {
                //it updates the city size (will apply on next regeneration)
                city->SetCitySize(citySizeGrid);
            }
            ImGui::Text("Grid: %dx%d (max %d buildings)", citySizeGrid, citySizeGrid, citySizeGrid * citySizeGrid);

            ImGui::Separator();
            ImGui::Text("Building Height Range:");

            //it shows building height controls
            bool heightChanged = false;
            if (ImGui::SliderFloat("Min Height", &minBuildingHeight, 5.0f, 50.0f)) {
                //it makes sure min doesn't exceed max
                if (minBuildingHeight > maxBuildingHeight - 5.0f) {
                    minBuildingHeight = maxBuildingHeight - 5.0f;
                }
                heightChanged = true;
            }

            if (ImGui::SliderFloat("Max Height", &maxBuildingHeight, 20.0f, 150.0f)) {
                //it makes sure max doesn't go below min
                if (maxBuildingHeight < minBuildingHeight + 5.0f) {
                    maxBuildingHeight = minBuildingHeight + 5.0f;
                }
                heightChanged = true;
            }

            if (heightChanged) {
                city->SetBuildingHeightRange(minBuildingHeight, maxBuildingHeight);
            }

            ImGui::Separator();
            ImGui::Text("Building Vertical Position:");

            //it shows Y offset control
            if (ImGui::SliderFloat("Y Offset", &buildingYOffset, -20.0f, 5.0f)) {
                city->SetBuildingYOffset(buildingYOffset);
            }
            ImGui::Text("(Negative = lower buildings)");

            ImGui::Separator();

            //it shows preset buttons
            ImGui::Text("Quick Presets:");
            if (ImGui::Button("Small City (5x5)")) {
                citySizeGrid = 5;
                minBuildingHeight = 10.0f;
                maxBuildingHeight = 40.0f;
                buildingYOffset = -5.0f;
                city->SetCitySize(citySizeGrid);
                city->SetBuildingHeightRange(minBuildingHeight, maxBuildingHeight);
                city->SetBuildingYOffset(buildingYOffset);
                city->Generate();
            }
            ImGui::SameLine();
            if (ImGui::Button("Medium City (8x8)")) {
                citySizeGrid = 8;
                minBuildingHeight = 15.0f;
                maxBuildingHeight = 60.0f;
                buildingYOffset = -5.0f;
                city->SetCitySize(citySizeGrid);
                city->SetBuildingHeightRange(minBuildingHeight, maxBuildingHeight);
                city->SetBuildingYOffset(buildingYOffset);
                city->Generate();
            }

            if (ImGui::Button("Large City (12x12)")) {
                citySizeGrid = 12;
                minBuildingHeight = 20.0f;
                maxBuildingHeight = 80.0f;
                buildingYOffset = -5.0f;
                city->SetCitySize(citySizeGrid);
                city->SetBuildingHeightRange(minBuildingHeight, maxBuildingHeight);
                city->SetBuildingYOffset(buildingYOffset);
                city->Generate();
            }
            ImGui::SameLine();
            if (ImGui::Button("Skyscraper City")) {
                citySizeGrid = 10;
                minBuildingHeight = 40.0f;
                maxBuildingHeight = 120.0f;
                buildingYOffset = -10.0f;
                city->SetCitySize(citySizeGrid);
                city->SetBuildingHeightRange(minBuildingHeight, maxBuildingHeight);
                city->SetBuildingYOffset(buildingYOffset);
                city->Generate();
            }

            ImGui::Separator();

            //it shows regenerate button
            if (ImGui::Button("Regenerate City")) {
                city->Generate();
            }
            ImGui::SameLine();
            ImGui::Text("Buildings: %d", (int)city->GetBuildings().size());

            //it shows current stats
            ImGui::Separator();
            ImGui::Text("Current Settings:");
            ImGui::BulletText("Grid: %dx%d", citySizeGrid, citySizeGrid);
            ImGui::BulletText("Heights: %.1f - %.1f units", minBuildingHeight, maxBuildingHeight);
            ImGui::BulletText("Y Offset: %.1f units", buildingYOffset);
            ImGui::BulletText("Total Buildings: %d", (int)city->GetBuildings().size());
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Traffic Controls")) {
            if (ImGui::Checkbox("Show Traffic", &showTraffic)) {
                traffic->SetTrafficVisible(showTraffic);
            }

            ImGui::Text("Dissolve Status:");
            if (traffic->IsDissolveComplete()) {
                if (showTraffic) {
                    ImGui::Text("Fully Visible");
                }
                else {
                    ImGui::Text("Fully Dissolved");
                }
            }
            else {
                ImGui::Text("Animating...");
            }

            // ImGui::Text("Press T to toggle traffic");
        }
        ImGui::Separator();

        if (ImGui::CollapsingHeader("Mini-Map Controls")) {
            ImGui::Checkbox("Show Mini-Map", &showMinimap);

            if (showMinimap) {
                ImGui::SliderFloat("Zoom Level", &minimapZoom, 20.0f, 350.0f);
                ImGui::Text("Controls:");
                ImGui::BulletText("Red marker = Spider-Man");
                ImGui::BulletText("Gray blocks = Buildings");
                ImGui::BulletText("TAB: Toggle on/off");

                ImGui::Separator();
                ImGui::Text("Mini-Map View:");

                ImGui::Image(
                    (void*)(intptr_t)minimapBuffer->GetColorTexture(),
                    ImVec2(250, 250),
                    ImVec2(0, 1),
                    ImVec2(1, 0)
                );
            }
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Performance Metrics")) {
            ImGui::Text("=== Frame Statistics ===");
            ImGui::Separator();

            if (fps >= 60.0f) {
                ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "FPS: %.1f", fps);
            }
            else if (fps >= 30.0f) {
                ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "FPS: %.1f", fps);
            }
            else {
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "FPS: %.1f", fps);
            }

            ImGui::Text("Frame Time: %.2f ms", deltaTime * 1000.0f);
            ImGui::Text("Min FPS: %.1f", minFPS);
            ImGui::Text("Max FPS: %.1f", maxFPS);
            ImGui::Text("Avg FPS: %.1f", avgFPS);

            ImGui::Separator();
            ImGui::Text("=== Scene Statistics ===");
            ImGui::Separator();

            ImGui::Text("Active Webs: %d", (int)activeWebs.size());
            ImGui::Text("Buildings: %d", (int)city->GetBuildings().size());
            ImGui::Text("Models Loaded: %d", (int)models.size());

            ImGui::Separator();
            ImGui::Text("=== Camera Info ===");
            ImGui::Separator();

            ImGui::Text("Position: (%.1f, %.1f, %.1f)", cameraPos.x, cameraPos.y, cameraPos.z);
            ImGui::Text("Front: (%.2f, %.2f, %.2f)", cameraFront.x, cameraFront.y, cameraFront.z);
            ImGui::Text("FOV: %.1f", fov);
            ImGui::Text("Yaw: %.1f  Pitch: %.1f", yaw, pitch);

            ImGui::Separator();
            ImGui::Text("=== Spider-Man Status ===");
            ImGui::Separator();

            ImGui::Text("Model Position: (%.1f, %.1f, %.1f)",
                currentModelPos.x, currentModelPos.y, currentModelPos.z);

            if (isSwinging) {
                ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "STATUS: SWINGING!");
                ImGui::Text("Swing Length: %.2f m", swingLength);
                float speed = glm::length(spiderManVelocity);
                ImGui::Text("Velocity: %.2f m/s", speed);
                ImGui::Text("Velocity Vector: (%.2f, %.2f, %.2f)",
                    spiderManVelocity.x, spiderManVelocity.y, spiderManVelocity.z);
                ImGui::Text("Anchor Point: (%.1f, %.1f, %.1f)",
                    swingAnchor.x, swingAnchor.y, swingAnchor.z);
            }
            else {
                ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "STATUS: Free Movement");
            }

            ImGui::Separator();
            if (ImGui::Button("Reset Min/Max FPS")) {
                minFPS = 999.0f;
                maxFPS = 0.0f;
            }
        }
        //it renders text overlays on top of everything
        for (auto& overlay : textOverlays) {
            float alpha = 1.0f - (overlay.lifetime / overlay.maxLifetime);

            float screenX = overlay.position.x * SCR_WIDTH;
            float screenY = overlay.position.y * SCR_HEIGHT;

            ImGui::SetNextWindowPos(ImVec2(screenX, screenY), ImGuiCond_Always);
            ImGui::SetNextWindowBgAlpha(0.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));

            std::string windowName = "Overlay##" + std::to_string((size_t)&overlay);
            ImGui::Begin(windowName.c_str(), nullptr,
                ImGuiWindowFlags_NoTitleBar |
                ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoInputs);

            ImGui::SetWindowFontScale(overlay.scale);

            ImVec4 textColor(overlay.color.r, overlay.color.g, overlay.color.b, alpha);
            ImVec4 outlineColor(0.0f, 0.0f, 0.0f, alpha);

            ImGui::SetCursorPos(ImVec2(2, 2));
            ImGui::TextColored(outlineColor, "%s", overlay.text.c_str());
            ImGui::SetCursorPos(ImVec2(0, 0));
            ImGui::TextColored(textColor, "%s", overlay.text.c_str());

            ImGui::End();
            ImGui::PopStyleVar(2);
        }
        if (ImGui::CollapsingHeader("Fog Controls")) {
            ImGui::Checkbox("Enable Fog", &useFog);

            if (useFog) {
                ImGui::ColorEdit3("Fog Color", &fogColor.r);

                ImGui::Separator();
                ImGui::Text("Fog Type:");
                const char* fogTypes[] = { "Linear", "Exponential", "Exponential² (Recommended)" };
                ImGui::Combo("Fog Algorithm", &fogType, fogTypes, 3);

                ImGui::Separator();

                if (fogType == 0) {
                    //it is linear fog (simple fade)
                    ImGui::Text("Linear Fog (Simple fade between distances)");
                    ImGui::SliderFloat("Fog Start Distance", &fogStart, 0.0f, 200.0f);
                    ImGui::SliderFloat("Fog End Distance", &fogEnd, 50.0f, 500.0f);
                }
                else {
                    //it is exponential fog (realistic distance hiding)
                    ImGui::Text("Exponential Fog (Realistic, hides distant objects)");
                    ImGui::SliderFloat("Fog Density", &fogDensity, 0.001f, 0.05f, "%.4f");
                    ImGui::Text("Higher density = objects disappear faster");

                    //it shows visual guide
                    if (fogDensity < 0.01f) {
                        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "Very Light Fog (Subtle)");
                    }
                    else if (fogDensity < 0.02f) {
                        ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.5f, 1.0f), "Moderate Fog (Recommended)");
                    }
                    else {
                        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.5f, 1.0f), "Heavy Fog (Dense)");
                    }

                    //it shows estimated visibility distance
                    float visibleDistance = 3.0f / fogDensity;
                    ImGui::BulletText("Objects hidden beyond: ~%.0f units", visibleDistance);
                }

                ImGui::Separator();
                ImGui::Text("Quick Presets:");

                if (ImGui::Button("Clear Day")) {
                    fogColor = glm::vec3(0.75f, 0.85f, 0.95f);
                    fogType = 1;
                    fogDensity = 0.008f;
                    fogStart = 100.0f;
                    fogEnd = 300.0f;
                }
                ImGui::SameLine();

                if (ImGui::Button("Misty Morning")) {
                    fogColor = glm::vec3(0.65f, 0.7f, 0.75f);
                    fogType = 1;
                    fogDensity = 0.015f;
                    fogStart = 50.0f;
                    fogEnd = 150.0f;
                }
                ImGui::SameLine();

                if (ImGui::Button("Heavy Fog")) {
                    fogColor = glm::vec3(0.5f, 0.55f, 0.6f);
                    fogType = 2;
                    fogDensity = 0.035f;
                    fogStart = 10.0f;
                    fogEnd = 80.0f;
                }

                if (ImGui::Button("Silent Hill Mode")) {
                    fogColor = glm::vec3(0.4f, 0.4f, 0.45f);
                    fogType = 2;
                    fogDensity = 0.045f;
                    fogStart = 5.0f;
                    fogEnd = 50.0f;
                }
                ImGui::SameLine();

                if (ImGui::Button("Spider-Verse Style")) {
                    fogColor = glm::vec3(0.6f, 0.65f, 0.75f);
                    fogType = 1;
                    fogDensity = 0.012f;
                    fogStart = 60.0f;
                    fogEnd = 200.0f;
                }

                ImGui::Separator();
                ImGui::Text("Current Settings:");
                ImGui::BulletText("Type: %s", fogTypes[fogType]);
                if (fogType > 0) {
                    ImGui::BulletText("Density: %.4f", fogDensity);
                }
                else {
                    ImGui::BulletText("Fade: %.0f - %.0f units", fogStart, fogEnd);
                }
            }
            else {
                ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "Fog disabled - all objects visible");
            }
        }

        ImGui::End();

        //it renders IMGUI elements using OpenGL
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        //it swaps buffers and polls IO events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    //it de-allocates all resources
    delete floorMesh;

    glDeleteVertexArrays(1, &skyboxVAO);
    glDeleteBuffers(1, &skyboxVBO);

    delete sceneBuffer;
    delete minimapBuffer;
    glDeleteVertexArrays(1, &quadVAO);
    glDeleteBuffers(1, &quadVBO);

    for (auto model : models) {
        delete model;
    }

    delete traffic;
    delete city;

    //it terminates GLFW
    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);

    //it resizes the framebuffer
    if (sceneBuffer) {
        sceneBuffer->Resize(width, height);
    }
}

//it processes all input
void processInput(GLFWwindow* window, myLib::CityGenerator* city)
{
    static bool pKeyWasPressed = false;

    //it tests if the user pressed b and if they did and blinnKeyPressed is false then it sets blinn to be the opposite value and 
    //sets blinnKeyPressed to be true 
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS && !blinnKeyPressed)
    {
        blinn = !blinn;
        blinnKeyPressed = true;
    }
    //it tests if the b key was released and if it was then it sets blinnKeyPressed to be false
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_RELEASE)
    {
        blinnKeyPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS && !pKeyWasPressed) //it tests if the user pressed p and also if the pKeyWasPressed is false and if it is then it sets 
        //isPerspective to the opposite and also sets pKeyWasPressed to be true 
    {
        isPerspective = !isPerspective;
        pKeyWasPressed = true;
    }
    else if (glfwGetKey(window, GLFW_KEY_P) == GLFW_RELEASE) //if the p key is released it sets the pKeyWasPressed to false
    {
        pKeyWasPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float cameraSpeed = static_cast<float>(2.5 * deltaTime); //it sets the speed of the camera 

    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) //it tests if the user pressed left shift and if they did then it sets the camera speed to be itself times 2 
        cameraSpeed *= 2.0f;

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) //it tests if the user pressed q and if they did then it sets camera position to be the value of camera position subtract itself and the 
        //value of cameraUp times camera speed to make it go down
        cameraPos -= cameraUp * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)//it tests if the user pressed e and if they did then it sets camera position to be the value of camera position add itself and the 
        //value of cameraUp times camera speed to make it go up 
        cameraPos += cameraUp * cameraSpeed;

    if (!isSwinging) //it tests if isSwinging is false and if it is then it allows the user to move the camera with WASD 
    {
        glm::vec3 previousPos = cameraPos;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            cameraPos += cameraSpeed * cameraFront;
            // cameraPos = city->ResolveCollision(cameraPos, previousPos); //it checks the collision
        }

        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            cameraPos -= cameraSpeed * cameraFront;
            // cameraPos = city->ResolveCollision(cameraPos, previousPos);
        }

        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
            //cameraPos = city->ResolveCollision(cameraPos, previousPos);
        }

        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
            //cameraPos = city->ResolveCollision(cameraPos, previousPos);
        }
        //it checks collision with buildings and triggers impact flash
        glm::vec3 newPos = city->ResolveCollision(cameraPos, previousPos);
        if (newPos != cameraPos) {
            if (!impactFreezeActive) {
                impactFreezeActive = true;
                impactFreezeTimer = IMPACT_FREEZE_DURATION;
                createTextOverlay("WHAM!", glm::vec2(0.5f, 0.5f),
                    glm::vec3(1.0f, 0.3f, 0.0f), 0.5f, 4.0f);
            }
        }
        cameraPos = newPos;
    }

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2) == GLFW_PRESS) //it tests if the the right mouse or mouse button 2 is pressed and if that is true
        //then it goes through some logic and more tests to see if it will lock or unlock the mouse 
    {
        if (!rightMousePressed) //if rightMousePressed is false then it sets firstMouse and rightMousePressed to be true
        {
            firstMouse = true;
            rightMousePressed = true;
        }
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //it locks the mouse 
    }
    else //if rightMousePressed is not true then it tests if it is true 
    {
        if (rightMousePressed) //it tests if rightMousePressed is true and if it is it sets it to false
        {
            rightMousePressed = false;
        }
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL); //it unlocks the mouse 
    }

    static bool mKeyWasPressed = false;

    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS && !mKeyWasPressed) {
        modelFallowsMouse = !modelFallowsMouse;
        mKeyWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_RELEASE) {
        mKeyWasPressed = false;
    }

    static bool nKeyWasPressed = false;

    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS && !nKeyWasPressed) {
        modelPositionFollowsMouse = !modelPositionFollowsMouse;
        nKeyWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_RELEASE) {
        nKeyWasPressed = false;
    }

    //it releases web with spacebar
    static bool releaseKeyWasPressed = false;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !releaseKeyWasPressed) {
        isSwinging = false;
        spiderManVelocity = glm::vec3(0.0f);
        releaseKeyWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE) {
        releaseKeyWasPressed = false;
    }
    //it toggles minimap with TAB key
    static bool tabKeyWasPressed = false;
    if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS && !tabKeyWasPressed) {
        showMinimap = !showMinimap;
        std::cout << "Mini-map toggled: " << (showMinimap ? "ON" : "OFF") << std::endl;
        tabKeyWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_RELEASE) {
        tabKeyWasPressed = false;
    }
}

//it is called whenever the mouse moves
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    mouseWorldPos.x = (xpos / SCR_WIDTH) * 2.0f - 1.0f;
    mouseWorldPos.y = -((ypos / SCR_HEIGHT) * 2.0f - 1.0f);

    if (!rightMousePressed) //it tests if rightMousePressed is not true and if that is right then it sets lastX to xpos, lastY to ypos and
        //then returns due to the mouse being used for the menu and not moving 
    {
        lastX = xpos;
        lastY = ypos;
        return;
    }

    if (firstMouse) //it tests if firstMouse is true and if it is then it sets lastX to xpos, lastY to ypos and sets firstMouse to be false
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; //it is reversed since y-coordinates go from bottom to top
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f; //it is the sensitivity value
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    //it makes sure that when pitch is out of bounds, screen doesn't get flipped
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

//it is called whenever the mouse scroll wheel scrolls
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    fov -= (float)yoffset; //it sets the fov to make a zoom with the mouse 
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 120.0f)
        fov = 120.0f;
}
/*#include <stdio.h>
#include <math.h>

#include <ew/external/glad.h>
#include <ew/ewMath/ewMath.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>
#include <Aaron/Shader.h>
#include <ew/external/stb_image.h>
#include <Aaron/Texture2D.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include "Aaron/Mesh.h"
#include "Aaron/MeshGenerator.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "Aaron/FrameBuffer.h"
#include "Aaron/Model.h"
#include "Aaron/CityGenerator.h"
#include "Aaron/TrafficManager.h"


//Website: https://www.khronos.org/opengl/wiki/
//Pendulum Physics(for Web Swinging)
//Video: "Coding Challenge #93: Double Pendulum" - The Coding Train

//YouTube : https://www.youtube.com/watch?v=uWzPe_S-RVE
//for : Pendulum physics concepts adapted for web - swinging
//Article : "Game Physics: Rope Physics"
//https ://www.gamedev.net/tutorials/programming/math-and-physics/
//for : Constraint - based rope / web physics

//GLM Math Library
//Website : https://github.com/g-truc/glm
// for : Vector / matrix math operations

//Cell Shading / Toon Shading
//Video : "Toon Shader Tutorial" - Brackeys
//YouTube : https://www.youtube.com/watch?v=RMt6DcaMxcE
//for : Cell shading technique concepts

//Article : "Cel Shading" - Lighthouse3D
//Website : http://www.lighthouse3d.com/tutorials/glsl-tutorial/toon-shader-version-ii/
//for : Edge detection and color quantization

//Chromatic Aberration
//Article : "Chromatic Aberration Post-Processing"
//Website : https ://docs.unity3d.com/Packages/com.unity.postprocessing@2.0/manual/Chromatic-Aberration.html
//for : RGB channel separation technique

//LearnOpenGL Cubemaps
//Website : https://learnopengl.com/Advanced-OpenGL/Cubemaps
//for : Skybox implementation technique

//AABB Collision Detection
//Article : "Axis-Aligned Bounding Box Collision"
//Website : https ://developer.mozilla.org/en-US/docs/Games/Techniques/3D_collision_detection
//for : Building collision detection

//Ray Casting
// Article : "Ray-Box Intersection"
// Website : https ://www.scratchapixel.com/lessons/3d-basic-rendering/minimal-ray-tracer-rendering-simple-shapes/ray-box-intersection
//for : Web shooting raycast implementation

//Refresher OpenGl
//Video : Welcome to OpenGL - The Cherno
//YouTube : https://www.youtube.com/watch?v=W3gAzLwfIP0&list=PLlrATfBNZ98foTJPJ_Ev03o2oq3-GGOS2
//for : a refessher and just small reminders

//small shader and blender help 
//Video : Shader Graph Tutorilas playlist and Introduction to Blender 
//YouTube : https://www.youtube.com/@Brackeys/playlists
//for: Shader effects, post-processing


//ThinMatrix - 3D Game Programming
//Channel : https://www.youtube.com/user/ThinMatrixKey Series:
//"OpenGL 3D Game Tutorial" (entire series)
//https ://www.youtube.com/playlist?list=PLRIWtICgwaX0u7Rf9zkZhLoLuZVfUksDP
//Mainly episodes 1 - 5 : Camera, terrain, entities
// "OpenGL Water Tutorial" (for reflection / shader effects)
//https ://www.youtube.com/playlist?list=PLRIWtICgwaX23jiqVByUs0bqhnalNTNZh

//Brackeys(Unity but shader concepts apply)
//Channel: https://www.youtube.com/c/Brackeys
//Key Videos :
//"Toon Shader Tutorial"
//https ://www.youtube.com/watch?v=RMt6DcaMxcE
//for : Cell shading concepts
//"Post Processing Effects"
//https ://www.youtube.com/watch?v=9tjYz6Ab0oc

//Victor Gordan - Modern OpenGL
//Channel : https://www.youtube.com/c/VictorGordan
//Full Tutorial Series :
//"OpenGL Tutorial" (22 videos)
//https ://www.youtube.com/playlist?list=PLPaoO-vpZnumdcb4tZc4x5Q-v7CkrQ6M-

//Coding Train(Physics)
//Channel: https://www.youtube.com/c/TheCodingTrain
//Physics Videos :
//"Coding Challenge #93: Double Pendulum"
//https ://www.youtube.com/watch?v=uWzPe_S-RVE
//for : Pendulum physics(web swing)
//"Coding Challenge #159: Simple Pendulum Simulation"
//https ://www.youtube.com/watch?v=NBWMtlbbOag
// "Coding Challenge #36: Blobby"
//https ://www.youtube.com/watch?v=rX5p-QRP6R4
//for : Physics simulation concepts

//Shader Programming
//"The Book of Shaders"
//https://thebookofshaders.com/
//Shadertoy(for effect inspiration)
//https ://www.shadertoy.com/
//Catlike Coding - Rendering Tutorials
// https ://catlikecoding.com/unity/tutorials/rendering/

//"Cel Shading Tutorial" - Roystan
//https ://roystan.net/articles/toon-shader.html
//for : Cartoon outline and banding

//"Procedural Generation in Games" - Sebastian Lague
//https ://www.youtube.com/watch?v=wbpMiKiSKm8&list=PLFt_AvWsXl0eBW2EiBtl_sxmDtSgZBxB3
//"Procedural City Generation" - Brackeys
//https ://www.youtube.com/watch?v=dycHQFEz8VI
//Wave Function Collapse(advanced)
//https ://www.youtube.com/watch?v=2SuvO4Gi7uY
//for : Grid - based generation concepts

//Physics Simulation
//"Game Physics in One Video" - Erin Catto(Box2D creator)
//https://www.youtube.com/watch?v=7_nKOET6zwI
//for : Physics fundamentals
//"Verlet Integration Tutorial"
//https://www.youtube.com/watch?v=3HjO_RGIjCU
//for : Physics integration method

//Collision Detection
//"AABB Collision Detection Tutorial"
//https://www.youtube.com/watch?v=8JJ-4JgR7Dg
//for : Building collision
//"Ray Casting Tutorial"
//https ://www.youtube.com/watch?v=TOEi6T2mtHo
//for : Web shooting raycast
// "3D Collision Detection" - javidx9
//https ://www.youtube.com/watch?v=D2a5fHX-Qrs

//"Understanding Matrices" - 3Blue1Brown
//https ://www.youtube.com/watch?v=kjBOesZCoqc&list=PLZHQObOWTQDPD3MizzM2xVFitgF8hE_ab
//"Quaternions Explained" - 3Blue1Brown
//https ://www.youtube.com/watch?v=d4EgbgTm0Bg

//OpenGL Wiki(Khronos)
//https://www.khronos.org/opengl/wiki/Main_Page
//https://www.khronos.org/opengl/wiki/Framebuffer_Object
//https://www.khronos.org/opengl/wiki/Blending
//GLSL Language Specification
//https ://www.khronos.org/registry/OpenGL/specs/gl/GLSLangSpec.4.60.pdf
//OpenGL Reference Pages
//https ://www.khronos.org/registry/OpenGL-Refpages/gl4/

//"Real-Time Rendering" (book reference)
//Website: https://www.realtimerendering.com/
//for : Advanced rendering techniques
//"Physically Based Rendering" (PBR book)
//https ://www.pbr-book.org/
// for : Rendering theory

//and more that I may have forgotten sorry 

//they are forward declarations of callback functions
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window, myLib::CityGenerator* city);

//they are the settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;
bool blinn = false; //it sets the blinn bool to false at the start 
bool blinnKeyPressed = false; //it sets and makes the blinnKeyPressed to false
bool rightMousePressed = false; //it sets and makes the rightMousePressed bool to be false at the start 

bool wireFrameMode = false;//it makes so wireframe mode can be toggled on and off 
int shadingMode = 2; //it changes the shading mode based on the value  0=UV, 1=Normal 2=Shading 

//they are the camera settings
//they are the camera's position, front, and up vectors all set as vec3
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f); //it is the camera's position in the world space
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f); //it is the direction that the camera is facing 
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f); //it is the up vector for the camera's orientation

bool firstMouse = true; //it sets the firstMouse to be true 
bool isPerspective = true; //it sets the isPerspective to be true 
float yaw = -90.0f;	//it is the horizontal rotation 
float pitch = 0.0f; //it is the vertical rotation 
float lastX = 800.0f / 2.0; //it is the last mouse x position 
float lastY = 600.0 / 2.0; //it is the last mouse y position 
float fov = 60.0f; //it is the field of view 

//they are the timing variables
float deltaTime = 0.0f;	//it is the time between current frame and last frame
float lastFrame = 0.0f;

//they are the lighting settings
glm::vec3 lightPos(1.2f, 1.0f, 2.0f); //it creates a vec3 for the light's position and sets it 
glm::vec3 lightColor(1.0f, 0.0f, 0.0f); //it creates a vec3 for the light and sets it to be red 
float ambientK = 1.0f; //it creates a float for ambient and sets it to 1 
float diffuseK = 1.0f; //it creates a float for diffuse and sets it to 1
float specularK = 1.0f; //it creates a float for specular and sets it to 1 
float shininess = 2.0f; //it creates a float for shininess and sets it to be 2
bool renderAsPoints = false; //it creates a bool for toggling the points to be rendered 
GLuint renderAsPointsLoc;//it creates the uniform location for point rendering mode

//they are the skybox variables
unsigned int skyboxVAO, skyboxVBO;
unsigned int cubemapTexture;

//they are the crosshatching controls
bool useCrosshatch = false; //it toggles the effect
float hatchScale = 1.0f; //it is the density of the hatching lines
float hatchRoation = 0.0f; //it is the rotation angle for the hatching pattern

//they are the cell shading controls
bool useCellShading = false; //it toggles the effect 
int cellLevels = 4; //it is the number of bands 
float celThreshold = 0.1f; //it is the sharpness of the transitions of the cells
bool useOutline = true; //it toggles the cartoon-like outlines 
float outlineThinkness = 0.2f; //it is the thickness of the outlines 

//it is the framebuffer for post processing 
Framebuffer* sceneBuffer = nullptr;

//it is the mini-map framebuffer
Framebuffer* minimapBuffer = nullptr;
bool showMinimap = true;
float minimapZoom = 100.0f;

//it is the post processing mode enum
enum PostProcessMode {
    POST_NONE = 0,
    POST_CROSSHATCH = 1,
    POST_CELLSHADING = 2,
    POST_SKETCH = 3,
    POST_OILPAINT = 4,
    POST_WATERCOLOR = 5,
    POST_PIXELATION = 6,
    POST_HALFTONE = 7,
    POST_BLOOM = 8,
    POST_FILMGRAIN = 9,
    POST_MOTIONBLUR = 10,
    POST_RADIALBLUR = 11,
    POST_CRT = 12,
    POST_VHS = 13,
    POST_ASCII = 14,
    POST_DITHERING = 15,
    POST_EMBOSS = 16,
    POST_SHARPEN = 17,
    POST_COMBINED = 18
};
int postProcessMode = POST_NONE;

//it is the render mode enum
enum RenderMode {
    RENDER_NORMAL = 0,
    RENDER_XRAY = 1,
    RENDER_DISSOLVE = 2,
    RENDER_HOLOGRAM = 3
};
int renderMode = RENDER_NORMAL;

//they are the X-Ray controls
glm::vec3 xrayColor = glm::vec3(0.0f, 0.8f, 1.0f);
float rimPower = 3.0f;
float xrayTransparency = 0.3f;
float rimIntensity = 1.5f;
float innerGlow = 0.2f;

//they are the Dissolve controls
float dissolveAmount = 0.5f;
float dissolveEdgeWidth = 0.1f;
glm::vec3 dissolveEdgeColor = glm::vec3(1.0f, 0.5f, 0.0f);
float dissolveNoiseScale = 3.0f;

//they are the Hologram controls
glm::vec3 holoColor = glm::vec3(0.0f, 1.0f, 0.8f);
float scanLineFrequency = 20.0f;
float scanLineSpeed = 2.0f;
float glitchIntensity = 0.3f;
float holoRimPower = 2.0f;
float holoTransparency = 0.4f;
float flickerSpeed = 5.0f;

//they are the Sketch controls
float sketchDensity = 5.0f;
float sketchIntensity = 0.8f;
float paperTexture = 0.3f;

//they are the Oil Paint controls
int brushRadius = 3;
float oilColorLevels = 8.0f;
float oilEdgeStrength = 0.5f;

//they are the Watercolor controls
float bleedAmount = 0.5f;
float edgeDarkening = 0.3f;
float paperGrain = 0.15f;
float colorIntensity = 1.2f;

//they are the Pixelation controls
float pixelSize = 8.0f;
bool colorReduction = true;
float pixelColorLevels = 8.0f;

//they are the Bloom controls
float bloomThreshold = 0.7f;
float bloomIntensity = 1.0f;
int bloomBlurPasses = 5;

//they are the Film Grain controls
float grainIntensity = 0.15f;
float grainScale = 2.0f;

//they are the Motion Blur controls
float motionBlurStrength = 0.5f;
glm::vec2 motionBlurDirection = glm::vec2(1.0f, 0.0f);

//they are the Radial Blur controls
float radialBlurStrength = 0.3f;
glm::vec2 radialBlurCenter = glm::vec2(0.5f, 0.5f);
int radialBlurSamples = 16;

//they are the CRT controls
float crtCurvature = 2.0f;
float scanlineIntensity = 0.3f;
float scanlineCount = 300.0f;

//they are the VHS controls
float vhsGlitchIntensity = 0.5f;
float vhsColorOffset = 0.005f;
float vhsNoiseIntensity = 0.3f;

//they are the ASCII controls
float asciiCharSize = 8.0f;
bool asciiUseColor = true;

//they are the Dithering controls
float ditherScale = 1.0f;
bool orderedDither = true;

//they are the Emboss controls
float embossStrength = 1.0f;

//they are the Sharpen controls
float sharpenStrength = 1.0f;

//they are the Halftone controls
float dotSize = 10.0f;

//they are the Combined Post-Process controls
bool useCombinedEffect = true;
float cellShadingWeight = 0.4f;
float crosshatchWeight = 0.3f;
float halftoneWeight = 0.3f;

bool combUseCellShading = true;
bool combUseCrosshatch = true;
bool combUseHalftone = true;

float dotScale = 0.1f;

bool combLayerFilmGrain = false;
bool combLayerDithering = false;
bool combLayerPixelation = false;
bool combLayerSharpen = false;
bool combLayerSketch = false;
bool combLayerOilPaint = false;
bool combLayerWatercolor = false;
bool combLayerRadialBlur = false;
bool combLayerVHS = false;

//they are the traffic controls
bool showTraffic = true; //it toggles traffic visibility

//they are the performance metrics variables
float fps = 0.0f;
int frameCount = 0;
float fpsTimer = 0.0f;
float minFPS = 999.0f;
float maxFPS = 0.0f;
float avgFPS = 0.0f;
bool showPerformanceWindow = true;

//they are the city generation controls
int citySizeGrid = 8; //it is the grid size (8x8 = 64 buildings max)
float minBuildingHeight = 15.0f; //it is the minimum building height
float maxBuildingHeight = 80.0f; //it is the maximum building height
float buildingYOffset = -5.0f; //it is how far down buildings start

//they are the fog controls
bool useFog = false; //it toggles fog on/off
glm::vec3 fogColor = glm::vec3(0.5f, 0.6f, 0.7f); //it is a light blue-gray fog
float fogStart = 50.0f; //it is the distance where fog starts
float fogEnd = 200.0f; //it is the distance where fog is fully dense
int fogType = 0; //it is 0=Linear, 1=Exponential, 2=Exponential Squared
float fogDensity = 0.02f; //it is used for exponential fog

//they are the Spider-Man animation controls
bool modelFallowsMouse = false; //it toggles the model following the mouse (rotation)
bool modelPositionFollowsMouse = false; //it toggles the model position following the mouse
glm::vec2 mouseWorldPos = glm::vec2(0.0f, 0.0f); //it stores the mouse world position
float modelTrackingSpeed = 5.0f; //it is the speed at which the model follows the mouse
float modelMoveSpeed = 2.0f; //it is the speed of the model movement
glm::vec3 currentModelPos = glm::vec3(0.0f, -1.0f, 0.0f);

// they are the Spider - Verse effect controls
bool combLayerChromaticAberration = false;
bool combLayerSpeedLines = false;
bool combLayerComicBorders = false;
bool combLayerImpactFlash = false;
bool combLayerGlitch = false;

float aberrationStrength = 0.003f;
float speedLineIntensity = 0.0f;
glm::vec2 speedCenter = glm::vec2(0.5f, 0.5f);
float borderSize = 0.02f;
float impactFlash = 0.0f;
glm::vec3 flashColor = glm::vec3(1.0f, 0.0f, 0.0f);
//float glitchIntensity = 0.0f;

//they are the impact freeze variables
bool impactFreezeActive = false;
float impactFreezeTimer = 0.0f;
const float IMPACT_FREEZE_DURATION = 0.15f;

//they are the text overlay variables
struct TextOverlay {
    std::string text;
    glm::vec2 position;
    float lifetime;
    float maxLifetime;
    glm::vec3 color;
    float scale;
};
std::vector<TextOverlay> textOverlays;

//it creates a text overlay at a position
void createTextOverlay(const std::string& text, const glm::vec2& position,
    const glm::vec3& color = glm::vec3(1.0f, 1.0f, 0.0f),
    float duration = 1.0f, float scale = 2.0f) {
    TextOverlay overlay;
    overlay.text = text;
    overlay.position = position;
    overlay.lifetime = 0.0f;
    overlay.maxLifetime = duration;
    overlay.color = color;
    overlay.scale = scale;
    textOverlays.push_back(overlay);
}




//they are the glitch transition variables
bool glitchTransitionActive = false;
float glitchTransitionTimer = 0.0f;
const float GLITCH_TRANSITION_DURATION = 0.5f;

//it is the web swing system structure
struct Web {
    glm::vec3 startPos;// it is where web starts (Spider-Man's hand)
    glm::vec3 endPos;// it is where web attaches
    float lifetime; // it is how long web has existed
    float maxLifetime; // it is when to delete web
    bool isActive; // it is if this web is currently attached
};

std::vector<Web> activeWebs;
float WEB_MAX_LIFETIME = 3.0f;  //it makes webs disappear after 3 seconds
const float WEB_SHOOT_DISTANCE = 25.0f;  //it is how far webs can reach

//they are the Web Swinging Physics variables
bool isSwinging = false;
glm::vec3 swingAnchor = glm::vec3(0.0f);  //it is where the web is attached
glm::vec3 spiderManVelocity = glm::vec3(0.0f);  //it is the current velocity
float swingLength = 0.0f;  //it is the length of the web
const float GRAVITY = -9.8f;
const float SWING_DAMPING = 0.98f;  //it is the air resistance
const float PLAYER_SWING_FORCE = 10.0f;  //it is how much control player has

//they are the Web Visual Settings
glm::vec3 webColor = glm::vec3(0.9f, 0.9f, 0.9f);
float webThickness = 0.02f;

std::vector<unsigned int> skyboxTextures;
int currentSkyboxIndex = 0;

std::vector<myLib::Model*> models;
int currentModelIndex = 0;

//it is the particle structure for web impact effects
struct Particle {
    glm::vec3 position;
    glm::vec3 velocity;
    float lifetime;
    float maxLifetime;
};

std::vector<Particle> webParticles;

//it creates web impact particles at the specified position
void createWebImpactParticles(const glm::vec3& position) {
    for (int i = 0; i < 20; i++) {
        Particle p;
        p.position = position;
        p.velocity = glm::vec3(
            (rand() % 200 - 100) / 100.0f,
            (rand() % 200 - 100) / 100.0f,
            (rand() % 200 - 100) / 100.0f
        ) * 2.0f;
        p.lifetime = 0.0f;
        p.maxLifetime = 0.5f;
        webParticles.push_back(p);
    }
}

//it creates a floor mesh with specified size and subdivisions
myLib::Mesh* createFloorMeshPtr(float size, int subdivisions) {
    myLib::MeshData data = myLib::createPlane(size, size, subdivisions);
    return new myLib::Mesh(data);
}

//it loads the skybox cube map
unsigned int loadCubemap(std::vector<std::string> faces)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    int width, height, nrChannels;
    for (unsigned int i = 0; i < faces.size(); i++)
    {
        unsigned char* data = stbi_load(faces[i].c_str(), &width, &height, &nrChannels, 0);
        if (data)
        {
            GLenum format = GL_RGB;
            if (nrChannels == 1)
                format = GL_RED;
            else if (nrChannels == 3)
                format = GL_RGB;
            else if (nrChannels == 4)
                format = GL_RGBA;

            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data
            );
            stbi_image_free(data);
            std::cout << "Loaded cubemap face " << i << ": " << faces[i] << " (" << width << "x" << height << ", " << nrChannels << " channels)" << std::endl;
        }
        else
        {
            std::cout << "Cubemap texture failed to load at path: " << faces[i] << std::endl;
            stbi_image_free(data);
        }
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return textureID;
}

//it sets up the skybox VAO/VBO
void setupSkybox(unsigned int& skyboxVAO, unsigned int& skyboxVBO)
{
    //they are the skybox vertices
    float skyboxVertices[] = {
        // positions          
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };

    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &skyboxVBO);
    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);
}

//they are the screen quad vertices for post processing 
float quadVertices[] = {
    // positions   // texCoords
    -1.0f,  1.0f,  0.0f, 1.0f,
    -1.0f, -1.0f,  0.0f, 0.0f,
     1.0f, -1.0f,  1.0f, 0.0f,

    -1.0f,  1.0f,  0.0f, 1.0f,
     1.0f, -1.0f,  1.0f, 0.0f,
     1.0f,  1.0f,  1.0f, 1.0f
};

unsigned int quadVAO, quadVBO;

//it sets up the screen quad for post-processing
void setupScreenQuad() {
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);

    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);

    //it sets the position attribute
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

    //it sets the TexCoord attribute
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glBindVertexArray(0);
}

//it renders the screen quad
void renderScreenQuad() {
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

//it draws a web line between two points
void drawWebLine(const glm::vec3& start, const glm::vec3& end, Shader& shader, const glm::mat4& view, const glm::mat4& projection) {
    //it creates line vertices
    float lineVertices[] = {
        start.x, start.y, start.z,
        end.x, end.y, end.z
    };

    static GLuint lineVAO = 0, lineVBO = 0;
    if (lineVAO == 0) {
        glGenVertexArrays(1, &lineVAO);
        glGenBuffers(1, &lineVBO);
    }

    glBindVertexArray(lineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(lineVertices), lineVertices, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //it draws the line
    shader.use();
    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);
    shader.setVec3ID("lineColor", webColor);

    glLineWidth(3.0f);
    glDrawArrays(GL_LINES, 0, 2);
    glLineWidth(1.0f);

    glBindVertexArray(0);
}

//it shoots a web from Spider-Man's position toward the mouse cursor
void shootWeb(const glm::vec3& spiderManPos, const glm::vec2& mousePos, const glm::mat4& view,
    const glm::mat4& projection, myLib::CityGenerator* city) {

    //it converts normalized device coordinates to screen coordinates
    float mouseX = mousePos.x * SCR_WIDTH * 0.5f + SCR_WIDTH * 0.5f;
    float mouseY = SCR_HEIGHT - (mousePos.y * SCR_HEIGHT * 0.5f + SCR_HEIGHT * 0.5f);  //it flips Y

    //it is the viewport for unprojection
    glm::vec4 viewport = glm::vec4(0, 0, SCR_WIDTH, SCR_HEIGHT);

    //it unprojects near and far points to create a ray
    glm::vec3 rayNear = glm::unProject(
        glm::vec3(mouseX, mouseY, 0.0f),
        view, projection, viewport
    );

    glm::vec3 rayFar = glm::unProject(
        glm::vec3(mouseX, mouseY, 1.0f),
        view, projection, viewport
    );

    //it calculates ray direction (from camera through mouse position)
    glm::vec3 rayDir = glm::normalize(rayFar - rayNear);

    //it outputs debug info
    std::cout << "Mouse Screen: (" << mouseX << ", " << mouseY << ")" << std::endl;
    std::cout << "Ray Origin: (" << rayNear.x << ", " << rayNear.y << ", " << rayNear.z << ")" << std::endl;
    std::cout << "Ray Dir: (" << rayDir.x << ", " << rayDir.y << ", " << rayDir.z << ")" << std::endl;

    //it tries to hit a building with raycast
    glm::vec3 webAttach;
    myLib::Building* hitBuilding = nullptr;

    if (city->RaycastToBuilding(rayNear, rayDir, WEB_SHOOT_DISTANCE, webAttach, &hitBuilding)) {
        std::cout << "✓ Web attached to building at: (" << webAttach.x << ", " << webAttach.y << ", " << webAttach.z << ")" << std::endl;
    }
    else {
        //it has a fallback: attach to point in space along the ray direction
        webAttach = rayNear + rayDir * WEB_SHOOT_DISTANCE;
        std::cout << "○ Web attached to air at: (" << webAttach.x << ", " << webAttach.y << ", " << webAttach.z << ")" << std::endl;
    }

    createWebImpactParticles(webAttach);

    //it creates new web
    Web newWeb;
    
    newWeb.startPos = spiderManPos;
    newWeb.endPos = webAttach;
    newWeb.lifetime = 0.0f;
    newWeb.maxLifetime = WEB_MAX_LIFETIME;
    newWeb.isActive = true;
   
    createTextOverlay("THWIP!", glm::vec2(0.5f, 0.4f),
        glm::vec3(1.0f, 1.0f, 0.0f), 0.8f, 3.0f);

    activeWebs.push_back(newWeb);

    //it starts swinging
    if (!isSwinging) {
        isSwinging = true;
        swingAnchor = webAttach;
        swingLength = glm::length(webAttach - spiderManPos);
        spiderManVelocity = glm::vec3(0.0f);
    }
}

//it updates the swing physics for Spider-Man
void updateSwingPhysics(float deltaTime, glm::vec3& spiderManPos, myLib::CityGenerator* city) {
    if (!isSwinging) return;

    //it stores previous position for collision resolution
    glm::vec3 previousPos = spiderManPos;

    //it calculates direction from anchor to Spider-Man
    glm::vec3 toSpidey = spiderManPos - swingAnchor;
    float currentLength = glm::length(toSpidey);
    glm::vec3 direction = glm::normalize(toSpidey);

    //it applies gravity
    spiderManVelocity.y += GRAVITY * deltaTime;

    //it applies velocity
    spiderManPos += spiderManVelocity * deltaTime;

    //it checks collision with buildings
    spiderManPos = city->ResolveCollision(spiderManPos, previousPos);

    //it constrains to swing length 
    glm::vec3 newToSpidey = spiderManPos - swingAnchor;
    float newLength = glm::length(newToSpidey);

    if (newLength > swingLength) {
        glm::vec3 constrainedPos = swingAnchor + glm::normalize(newToSpidey) * swingLength;

        //it checks if constrained position would cause collision
        constrainedPos = city->ResolveCollision(constrainedPos, spiderManPos);

        glm::vec3 displacement = spiderManPos - constrainedPos;
        glm::vec3 tangent = glm::normalize(glm::cross(glm::cross(direction, spiderManVelocity), direction));
        spiderManVelocity = tangent * glm::dot(spiderManVelocity, tangent);

        spiderManPos = constrainedPos;
    }

    //it applies damping
    spiderManVelocity *= SWING_DAMPING;

    //it handles player input for swing control
    glm::vec3 tangentDir = glm::normalize(glm::cross(glm::vec3(0, 1, 0), direction));

    if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_A) == GLFW_PRESS) {
        spiderManVelocity -= tangentDir * PLAYER_SWING_FORCE * deltaTime;
    }
    if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_D) == GLFW_PRESS) {
        spiderManVelocity += tangentDir * PLAYER_SWING_FORCE * deltaTime;
    }
    if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_W) == GLFW_PRESS) {
        if (swingLength > 2.0f) {
            swingLength -= 5.0f * deltaTime;
        }
    }
    if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_S) == GLFW_PRESS) {
        swingLength += 5.0f * deltaTime;
    }

    //it checks if Spider-Man hit the ground
    if (spiderManPos.y <= -1.0f) {
        spiderManPos.y = -1.0f;
        spiderManVelocity.y = 0.0f;

        //it stops swinging if hit ground
        if (spiderManVelocity.y < 0) {
            isSwinging = false;
            spiderManVelocity = glm::vec3(0.0f);
        }
    }
}

int main()
{
    //it initializes and configures glfw
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    //it creates the glfw window
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    //it registers callback functions for window events
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    //it tells GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    //it loads all OpenGL function pointers with glad
    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    //it initializes ImGUI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init();

    //it configures global opengl state
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    //it builds and compiles our shader program
    Shader lightingShader("assets/basic_lighting.vert", "assets/basic_lighting.frag");
    Shader lightCubeShader("assets/light_cube.vert", "assets/light_cube.frag");
    Shader modelShader("assets/model.vert", "assets/model.frag");

    Shader xrayShader("assets/XRay.vert", "assets/XRay.frag");
    Shader dissolveShader("assets/Dissolve.vert", "assets/Dissolve.frag");
    Shader hologramShader("assets/Hologram.vert", "assets/Hologram.frag");

    Shader postProcessSketch("assets/PostProcess.vert", "assets/PostProcess_Sketch.frag");
    Shader postProcessOilPaint("assets/PostProcess.vert", "assets/PostProcess_OilPaint.frag");
    Shader postProcessWatercolor("assets/PostProcess.vert", "assets/PostProcess_Watercolor.frag");
    Shader postProcessPixelation("assets/PostProcess.vert", "assets/PostProcess_Pixelation.frag");
    Shader postProcessHalftone("assets/PostProcess.vert", "assets/PostProcess_Halftone.frag");

    Shader postProcessBloom("assets/PostProcess.vert", "assets/PostProcess_Bloom.frag");
    Shader postProcessFilmGrain("assets/PostProcess.vert", "assets/PostProcess_FilmGrain.frag");
    Shader postProcessMotionBlur("assets/PostProcess.vert", "assets/PostProcess_MotionBlur.frag");
    Shader postProcessRadialBlur("assets/PostProcess.vert", "assets/PostProcess_RadialBlur.frag");
    Shader postProcessCRT("assets/PostProcess.vert", "assets/PostProcess_CRT.frag");
    Shader postProcessVHS("assets/PostProcess.vert", "assets/PostProcess_VHS.frag");
    Shader postProcessASCII("assets/PostProcess.vert", "assets/PostProcess_ASCII.frag");
    Shader postProcessDithering("assets/PostProcess.vert", "assets/PostProcess_Dithering.frag");
    Shader postProcessEmboss("assets/PostProcess.vert", "assets/PostProcess_Emboss.frag");
    Shader postProcessSharpen("assets/PostProcess.vert", "assets/PostProcess_Sharpen.frag");
    Shader postProcessChromaticAberration("assets/PostProcess.vert", "assets/PostProcess_ChromaticAberration.frag");
    Shader postProcessSpeedLines("assets/PostProcess.vert", "assets/PostProcess_SpeedLines.frag");
    Shader postProcessComicBorders("assets/PostProcess.vert", "assets/PostProcess_ComicBorders.frag");
    Shader postProcessImpactFlash("assets/PostProcess.vert", "assets/PostProcess_ImpactFlash.frag");
    Shader postProcessGlitch("assets/PostProcess.vert", "assets/PostProcess_Glitch.frag");

    Shader postProcessBasic("assets/PostProcess.vert", "assets/PostProcess_Basic.frag");
    Shader postProcessCrosshatch("assets/PostProcess.vert", "assets/PostProcess_Crosshatch.frag");
    Shader postProcessCell("assets/PostProcess.vert", "assets/PostProcess_CellShading.frag");
    Shader webLineShader("assets/webLine.vert", "assets/webLine.frag");

    Shader postProcessCombined("assets/PostProcess.vert", "assets/PostProcess_Combined.frag");

    //it sets up the screen quad
    setupScreenQuad();

    //it loads the models
    models.push_back(new myLib::Model("assets/models/spidermanTextured.fbx"));
    models.push_back(new myLib::Model("assets/models/JeffTexturedF.fbx"));
    models.push_back(new myLib::Model("assets/models/Robot.fbx"));
    models.push_back(new myLib::Model("assets/models/MOONN.fbx"));

    models.push_back(new myLib::Model("assets/models/BlackSpiderMan.fbx"));
    models.push_back(new myLib::Model("assets/models/IronSpidermans.fbx"));
    models.push_back(new myLib::Model("assets/models/ManSpiderF.fbx"));
    models.push_back(new myLib::Model("assets/models/ScaryJeffy.fbx"));
    models.push_back(new myLib::Model("assets/models/SpiderBot.fbx"));

    //it creates the frame buffer
    sceneBuffer = new Framebuffer(SCR_WIDTH, SCR_HEIGHT);

    //it creates the mini-map framebuffer
    minimapBuffer = new Framebuffer(300, 300);

    Shader buildingShader("assets/building.vert", "assets/building.frag");

    //it creates the city
    myLib::CityGenerator* city = new myLib::CityGenerator(8, 20); //it starts with 8x8 grid
    city->SetExclusionZone(glm::vec3(0.0f, 0.0f, 0.0f), 15.0f);
    city->SetBuildingHeightRange(15.0f, 80.0f); //it sets taller buildings (15 to 80 units)
    city->SetBuildingYOffset(-5.0f); //it lowers buildings by 5 units
    city->Generate();


    //it creates the traffic
    myLib::TrafficManager* traffic = new myLib::TrafficManager(city);

    Shader skyboxShader("assets/SkyBox.vert", "assets/SkyBox.frag");

    Texture2D texture1("assets/textures/Homer.png", GL_LINEAR, GL_CLAMP_TO_EDGE);
    Texture2D floorTexture("assets/textures/Pavement.png", GL_LINEAR, GL_REPEAT);

    setupSkybox(skyboxVAO, skyboxVBO);

    std::vector<std::string> faces = {
        "assets/SkyBox/px1.png",  //it is right
        "assets/SkyBox/nx1.png", //it is left
        "assets/SkyBox/py1.png", //it is top
        "assets/SkyBox/ny1.png", //it is bottom
        "assets/SkyBox/nz1.png", //it is front
        "assets/SkyBox/pz1.png" //it is back
    };

    std::vector<std::string> faces2 = {
        "assets/SkyBox/NightBox/px1.png",  //it is right
        "assets/SkyBox/NightBox/nx1.png", //it is left
        "assets/SkyBox/NightBox/py1.png", //it is top
        "assets/SkyBox/NightBox/ny1.png", //it is bottom
        "assets/SkyBox/NightBox/nz1.png", //it is front
        "assets/SkyBox/NightBox/pz1.png" //it is back
    };

    skyboxTextures.push_back(loadCubemap(faces));
    skyboxTextures.push_back(loadCubemap(faces2));

    //it creates the floor mesh
    myLib::Mesh* floorMesh = createFloorMeshPtr(450.0f, 50);

    //it is the render loop
    while (!glfwWindowShouldClose(window))
    {
        //it handles per-frame time logic
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;


        //it updates text overlays
        for (size_t i = 0; i < textOverlays.size(); ) {
            textOverlays[i].lifetime += deltaTime;
            if (textOverlays[i].lifetime >= textOverlays[i].maxLifetime) {
                textOverlays.erase(textOverlays.begin() + i);
            }
            else {
                textOverlays[i].position.y -= 0.1f * deltaTime;
                i++;
            }
        }

        //it updates impact freeze
        if (impactFreezeActive) {
            impactFreezeTimer -= deltaTime;
            impactFlash = 1.0f - (impactFreezeTimer / IMPACT_FREEZE_DURATION);

            if (impactFreezeTimer <= 0.0f) {
                impactFreezeActive = false;
                impactFlash = 0.0f;
            }
        }

        //it updates glitch transition
        if (glitchTransitionActive) {
            glitchTransitionTimer -= deltaTime;
            glitchIntensity = glitchTransitionTimer / GLITCH_TRANSITION_DURATION;

            if (glitchTransitionTimer <= 0.0f) {
                glitchTransitionActive = false;
                glitchIntensity = 0.0f;
            }
        }

        //it calculates speed lines based on swing velocity
        if (isSwinging) {
            float speed = glm::length(spiderManVelocity);
            speedLineIntensity = glm::clamp(speed / 20.0f, 0.0f, 0.8f);
        }
        else {
            speedLineIntensity = glm::max(0.0f, speedLineIntensity - deltaTime * 2.0f);
        }


        //it calculates FPS
        frameCount++;
        fpsTimer += deltaTime;
        if (fpsTimer >= 1.0f) {
            fps = frameCount / fpsTimer;
            if (fps < minFPS) minFPS = fps;
            if (fps > maxFPS) maxFPS = fps;
            avgFPS = avgFPS * 0.95f + fps * 0.05f;
            frameCount = 0;
            fpsTimer = 0.0f;
        }

        //it processes input
        processInput(window, city);

        //=================================================================
        //it renders the mini-map first
        //=================================================================
        if (showMinimap) {
            minimapBuffer->Bind();
            glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glm::mat4 minimapProjection = glm::ortho(
                -minimapZoom, minimapZoom,
                -minimapZoom, minimapZoom,
                0.1f, 500.0f
            );

            glm::mat4 minimapView = glm::lookAt(
                glm::vec3(cameraPos.x, 150.0f, cameraPos.z),
                glm::vec3(cameraPos.x, 0.0f, cameraPos.z),
                glm::vec3(0.0f, 0.0f, -1.0f)
            );

            buildingShader.use();
            buildingShader.setVec3ID("viewPos", glm::vec3(cameraPos.x, 150.0f, cameraPos.z));
            buildingShader.setMat4("view", minimapView);
            buildingShader.setMat4("projection", minimapProjection);
            buildingShader.setBool("useFog", false); //it disables fog for minimap
            city->Render(buildingShader, minimapView, minimapProjection, currentFrame);

            modelShader.use();
            modelShader.setMat4("projection", minimapProjection);
            modelShader.setMat4("view", minimapView);
            //it sets fog uniforms for Spider-Man model
            modelShader.setBool("useFog", useFog);
            modelShader.setVec3ID("fogColor", fogColor);
            modelShader.setFloat("fogStart", fogStart);
            modelShader.setFloat("fogEnd", fogEnd);

            glm::mat4 spiderIndicator = glm::mat4(1.0f);
            spiderIndicator = glm::translate(spiderIndicator, currentModelPos);
            spiderIndicator = glm::scale(spiderIndicator, glm::vec3(5.0f, 20.0f, 5.0f));
            modelShader.setMat4("model", spiderIndicator);
            modelShader.setVec3ID("viewPos", glm::vec3(cameraPos.x, 150.0f, cameraPos.z));
            modelShader.setVec3ID("lightPos", lightPos);
            modelShader.setVec3ID("lightColor", glm::vec3(1.0f, 0.0f, 0.0f));
            modelShader.setBool("blinn", blinn);
            modelShader.setFloat("ambientStrength", 1.0f); //it is full ambient so it's always visible
            modelShader.setFloat("diffuseStrength", diffuseK);
            modelShader.setFloat("specularStrength", specularK);
            modelShader.setFloat("shininess", shininess);

            static myLib::Mesh* indicatorMesh = nullptr;
            if (indicatorMesh == nullptr) {
                myLib::MeshData cubeData = myLib::createCube(1.0f);
                indicatorMesh = new myLib::Mesh(cubeData);
            }
            indicatorMesh->draw(false);

            minimapBuffer->UnBind();
        }

        //it begins rendering to the framebuffer
        sceneBuffer->Bind();
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        //it creates the projection matrix
        glm::mat4 projection;
        if (isPerspective) //it checks if isPerspective is true and if it is then it sets it to be using projection viewing and if not then it sets it to use ortho projection 
        {
            projection = glm::perspective(glm::radians(fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.05f, 1000.0f);
        }
        else
        {
            float orthoSize = 10.0f;
            float aspectRatio = (float)SCR_WIDTH / (float)SCR_HEIGHT;
            projection = glm::ortho(-orthoSize * aspectRatio, orthoSize * aspectRatio, -orthoSize, orthoSize, 0.1f, 1000.0f);
        }

        //it creates the camera/view transformation
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);

        //it renders the skybox
        glDepthFunc(GL_LEQUAL);//it changes the depth function so skybox renders at max depth
        skyboxShader.use();
        skyboxShader.setInt("skybox", 0);
        //it removes the translation from view matrix so that it keeps skybox centered on camera
        glm::mat4 skyboxView = glm::mat4(glm::mat3(view));
        skyboxShader.setMat4("view", skyboxView);
        skyboxShader.setMat4("projection", projection);
        glBindVertexArray(skyboxVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTextures[currentSkyboxIndex]);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glDepthFunc(GL_LESS);

        //it determines the active shader based on render mode
        Shader* activeShader = &lightingShader;

        if (renderMode == RENDER_XRAY) {
            activeShader = &xrayShader;
        }
        else if (renderMode == RENDER_DISSOLVE) {
            activeShader = &dissolveShader;
        }
        else if (renderMode == RENDER_HOLOGRAM) {
            activeShader = &hologramShader;
        }

        activeShader->use();

        //it sets common shader uniforms
        activeShader->setVec3("objectColor", 1.0f, 0.5f, 0.31f);
        activeShader->setFloat("ambientK", ambientK);
        activeShader->setFloat("diffuseK", diffuseK);
        activeShader->setFloat("specularK", specularK);
        activeShader->setFloat("shininess", shininess);
        activeShader->setVec3ID("lightColor", lightColor);
        activeShader->setVec3ID("lightPos", lightPos);
        activeShader->setVec3ID("viewPos", cameraPos);
        activeShader->setMat4("projection", projection);
        activeShader->setMat4("view", view);

        //it sets mode-specific shader uniforms
        if (renderMode == RENDER_NORMAL) {
            lightingShader.setInt("blinn", blinn);
            lightingShader.setBool("useTexture", true);
            texture1.Bind(0);
            lightingShader.setInt("texture1", 0);
            lightingShader.setInt("shadingMode", shadingMode);
            lightingShader.setBool("useFog", useFog);
            lightingShader.setVec3ID("fogColor", fogColor);
            lightingShader.setFloat("fogStart", fogStart);
            lightingShader.setFloat("fogEnd", fogEnd);
            lightingShader.setFloat("fogDensity", fogDensity);
        }
        else if (renderMode == RENDER_XRAY) {
            xrayShader.setVec3ID("xrayColor", xrayColor);
            xrayShader.setFloat("rimPower", rimPower);
            xrayShader.setFloat("transparency", xrayTransparency);
            xrayShader.setFloat("rimIntensity", rimIntensity);
            xrayShader.setFloat("innerGlow", innerGlow);
        }
        else if (renderMode == RENDER_DISSOLVE) {
            dissolveShader.setVec3("objectColor", 1.0f, 0.5f, 0.31f);
            dissolveShader.setFloat("dissolveAmount", dissolveAmount);
            dissolveShader.setFloat("edgeWidth", dissolveEdgeWidth);
            dissolveShader.setVec3ID("edgeColor", dissolveEdgeColor);
            dissolveShader.setFloat("noiseScale", dissolveNoiseScale);
        }
        else if (renderMode == RENDER_HOLOGRAM) {
            hologramShader.setFloat("time", glfwGetTime());
            hologramShader.setVec3ID("holoColor", holoColor);
            hologramShader.setFloat("scanLineFrequency", scanLineFrequency);
            hologramShader.setFloat("scanLineSpeed", scanLineSpeed);
            hologramShader.setFloat("glitchIntensity", glitchIntensity);
            hologramShader.setFloat("rimPower", holoRimPower);
            hologramShader.setFloat("transparency", holoTransparency);
            hologramShader.setFloat("flickerSpeed", flickerSpeed);
        }

        //it draws the floor
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, -1.0f, 0.0f));
        activeShader->setMat4("model", model);
        glActiveTexture(GL_TEXTURE0);
        floorTexture.Bind();
        activeShader->setInt("_Texture", 0);
        if (renderAsPoints) {
            glPointSize(5.0f);
        }
        glm::mat3 normalMatrix = glm::mat3(glm::transpose(glm::inverse(model)));
        activeShader->setMat3("normalMatrix", normalMatrix);
        floorMesh->draw(renderAsPoints);

        //it shoots webs when left mouse button is clicked
        static bool leftMouseWasPressed = false;
        if (!ImGui::GetIO().WantCaptureMouse &&
            glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS &&
            !leftMouseWasPressed) {
            shootWeb(currentModelPos, mouseWorldPos, view, projection, city);
            leftMouseWasPressed = true;
        }
        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) {
            leftMouseWasPressed = false;
        }

        //it updates swing physics
        if (isSwinging) {
            updateSwingPhysics(deltaTime, currentModelPos, city);
        }

        //it updates and draws webs
        for (size_t i = 0; i < activeWebs.size(); ) {
            activeWebs[i].lifetime += deltaTime;

            //it removes old webs
            if (activeWebs[i].lifetime >= activeWebs[i].maxLifetime) {
                activeWebs.erase(activeWebs.begin() + i);
                continue;
            }

            //it updates start position to follow Spider-Man
            activeWebs[i].startPos = currentModelPos;

            //it draws the web
            float alpha = 1.0f - (activeWebs[i].lifetime / activeWebs[i].maxLifetime);
            webColor = glm::vec3(0.9f * alpha, 0.9f * alpha, 0.9f * alpha);
            drawWebLine(activeWebs[i].startPos, activeWebs[i].endPos, webLineShader, view, projection);

            i++;
        }

        //it draws active swing web (brighter)
        if (isSwinging) {
            webColor = glm::vec3(1.0f, 1.0f, 1.0f);
            drawWebLine(currentModelPos, swingAnchor, webLineShader, view, projection);
        }

        modelShader.use();

        //it sets view/projection transformations
        projection = glm::perspective(glm::radians(fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        modelShader.setMat4("projection", projection);
        modelShader.setMat4("view", view);


        //it checks if position following is enabled, calculates new position
        if (modelPositionFollowsMouse) {
            //it unprojects mouse position to world space at a fixed depth
            glm::vec4 viewport = glm::vec4(0, 0, SCR_WIDTH, SCR_HEIGHT);

            //it uses a ray from the camera through the mouse position
            glm::vec3 rayNear = glm::unProject(
                glm::vec3(mouseWorldPos.x * SCR_WIDTH * 0.5f + SCR_WIDTH * 0.5f,
                    mouseWorldPos.y * SCR_HEIGHT * 0.5f + SCR_HEIGHT * 0.5f,
                    0.0f),
                view, projection, viewport
            );

            glm::vec3 rayFar = glm::unProject(
                glm::vec3(mouseWorldPos.x * SCR_WIDTH * 0.5f + SCR_WIDTH * 0.5f,
                    mouseWorldPos.y * SCR_HEIGHT * 0.5f + SCR_HEIGHT * 0.5f,
                    1.0f),
                view, projection, viewport
            );

            //it calculates ray direction
            glm::vec3 rayDir = glm::normalize(rayFar - rayNear);

            //it intersects with a plane at y = -1 (where the model sits)
            float t = (-1.0f - rayNear.y) / rayDir.y;
            glm::vec3 targetPos = rayNear + rayDir * t;

            //it smoothly interpolates to target position
            currentModelPos.x = glm::mix(currentModelPos.x, targetPos.x, modelMoveSpeed * deltaTime);
            currentModelPos.z = glm::mix(currentModelPos.z, targetPos.z, modelMoveSpeed * deltaTime);
        }

        //it renders the loaded model
        model = glm::mat4(1.0f);
        model = glm::translate(model, currentModelPos);
        model = glm::scale(model, glm::vec3(1.0f, 1.0f, 1.0f));

        //it makes model rotation follow mouse
        if (modelFallowsMouse) {
            //it unprojects mouse position to world space
            glm::vec4 viewport = glm::vec4(0, 0, SCR_WIDTH, SCR_HEIGHT);
            glm::vec3 mouseWorld = glm::unProject(
                glm::vec3(mouseWorldPos.x * SCR_WIDTH * 0.5f + SCR_WIDTH * 0.5f,
                    mouseWorldPos.y * SCR_HEIGHT * 0.5f + SCR_HEIGHT * 0.5f,
                    0.5f),
                view, projection, viewport
            );

            //it calculates angle to rotate towards mouse
            glm::vec3 direction = glm::normalize(mouseWorld - currentModelPos);
            float targetAngle = atan2(direction.x, direction.z);

            //it applies rotation (smooth following)
            model = glm::translate(model, glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::rotate(model, targetAngle, glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::translate(model, glm::vec3(0.0f, 0.1f, 0.0f));
        }

        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(-1.0f, 0.0f, 0.0f));
        modelShader.setMat4("model", model);

        modelShader.setBool("blinn", blinn);
        modelShader.setFloat("ambientStrength", ambientK);
        modelShader.setFloat("diffuseStrength", diffuseK);
        modelShader.setFloat("specularStrength", specularK);
        modelShader.setFloat("shininess", shininess);
        modelShader.setVec3ID("lightColor", lightColor);
        modelShader.setVec3ID("lightPos", lightPos);
        modelShader.setVec3ID("viewPos", cameraPos);

        models[currentModelIndex]->Draw(modelShader);

        //it renders the city buildings
        buildingShader.use();
        buildingShader.setVec3ID("viewPos", cameraPos);
        city->Render(buildingShader, view, projection, currentFrame);

        //it updates traffic
        traffic->Update(deltaTime);

        //it sets up shaders for traffic
        modelShader.use();
        modelShader.setVec3ID("viewPos", cameraPos);
        modelShader.setVec3ID("lightPos", lightPos);
        modelShader.setVec3ID("lightColor", lightColor);
        modelShader.setMat4("projection", projection);
        modelShader.setMat4("view", view);
        modelShader.setBool("blinn", blinn);
        modelShader.setFloat("ambientStrength", ambientK);
        modelShader.setFloat("diffuseStrength", diffuseK);
        modelShader.setFloat("specularStrength", specularK);
        modelShader.setFloat("shininess", shininess);

        //it sets up dissolve shader
        dissolveShader.use();
        dissolveShader.setVec3ID("viewPos", cameraPos);
        dissolveShader.setVec3ID("lightPos", lightPos);
        dissolveShader.setVec3ID("lightColor", lightColor);
        dissolveShader.setMat4("projection", projection);
        dissolveShader.setMat4("view", view);
        dissolveShader.setVec3("objectColor", 1.0f, 0.5f, 0.31f);

        //it renders traffic with dissolve animation
        traffic->RenderWithDissolve(modelShader, dissolveShader);

        //it unbinds the framebuffer and renders to screen with post-processing
        sceneBuffer->UnBind();
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glDisable(GL_DEPTH_TEST);

        Shader* postShader = nullptr;

        if (postProcessMode == POST_CROSSHATCH) {
            postShader = &postProcessCrosshatch;
            postShader->use();
            postShader->setFloat("hatchScale", hatchScale);
            postShader->setFloat("hatchRotation", hatchRoation);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_CELLSHADING) {
            postShader = &postProcessCell;
            postShader->use();
            postShader->setInt("celLevels", cellLevels);
            postShader->setFloat("celThreshold", celThreshold);
            postShader->setBool("useOutline", useOutline);
            postShader->setFloat("outlineThickness", outlineThinkness);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_SKETCH) {
            postShader = &postProcessSketch;
            postShader->use();
            postShader->setFloat("sketchDensity", sketchDensity);
            postShader->setFloat("sketchIntensity", sketchIntensity);
            postShader->setFloat("paperTexture", paperTexture);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_OILPAINT) {
            postShader = &postProcessOilPaint;
            postShader->use();
            postShader->setInt("brushRadius", brushRadius);
            postShader->setFloat("colorLevels", oilColorLevels);
            postShader->setFloat("edgeStrength", oilEdgeStrength);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_WATERCOLOR) {
            postShader = &postProcessWatercolor;
            postShader->use();
            postShader->setFloat("bleedAmount", bleedAmount);
            postShader->setFloat("edgeDarkening", edgeDarkening);
            postShader->setFloat("paperGrain", paperGrain);
            postShader->setFloat("colorIntensity", colorIntensity);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_PIXELATION) {
            postShader = &postProcessPixelation;
            postShader->use();
            postShader->setFloat("pixelSize", pixelSize);
            postShader->setBool("colorReduction", colorReduction);
            postShader->setFloat("colorLevels", pixelColorLevels);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_HALFTONE) {
            postShader = &postProcessHalftone;
            postShader->use();
            postShader->setFloat("dotScale", dotSize);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_BLOOM) {
            postShader = &postProcessBloom;
            postShader->use();
            postShader->setFloat("threshold", bloomThreshold);
            postShader->setFloat("intensity", bloomIntensity);
            postShader->setInt("blurPasses", bloomBlurPasses);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_FILMGRAIN) {
            postShader = &postProcessFilmGrain;
            postShader->use();
            postShader->setFloat("time", glfwGetTime());
            postShader->setFloat("grainIntensity", grainIntensity);
            postShader->setFloat("grainScale", grainScale);
        }
        else if (postProcessMode == POST_MOTIONBLUR) {
            postShader = &postProcessMotionBlur;
            postShader->use();
            postShader->setFloat("blurStrength", motionBlurStrength);
            postShader->setVec2ID("blurDirection", motionBlurDirection);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_RADIALBLUR) {
            postShader = &postProcessRadialBlur;
            postShader->use();
            postShader->setFloat("blurStrength", radialBlurStrength);
            postShader->setVec2ID("center", radialBlurCenter);
            postShader->setInt("samples", radialBlurSamples);
        }
        else if (postProcessMode == POST_CRT) {
            postShader = &postProcessCRT;
            postShader->use();
            postShader->setFloat("curvature", crtCurvature);
            postShader->setFloat("scanlineIntensity", scanlineIntensity);
            postShader->setFloat("scanlineCount", scanlineCount);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_VHS) {
            postShader = &postProcessVHS;
            postShader->use();
            postShader->setFloat("time", glfwGetTime());
            postShader->setFloat("glitchIntensity", vhsGlitchIntensity);
            postShader->setFloat("colorOffset", vhsColorOffset);
            postShader->setFloat("noiseIntensity", vhsNoiseIntensity);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_ASCII) {
            postShader = &postProcessASCII;
            postShader->use();
            postShader->setFloat("charSize", asciiCharSize);
            postShader->setBool("useColor", asciiUseColor);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_DITHERING) {
            postShader = &postProcessDithering;
            postShader->use();
            postShader->setFloat("ditherScale", ditherScale);
            postShader->setBool("ordered", orderedDither);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_EMBOSS) {
            postShader = &postProcessEmboss;
            postShader->use();
            postShader->setFloat("strength", embossStrength);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_SHARPEN) {
            postShader = &postProcessSharpen;
            postShader->use();
            postShader->setFloat("strength", sharpenStrength);
            postShader->setVec2ID("resolution", glm::vec2(SCR_WIDTH, SCR_HEIGHT));
        }
        else if (postProcessMode == POST_COMBINED) {
            postShader = &postProcessCombined;
            postShader->use();

            //it sets texture uniforms
            postShader->setInt("screenTexture", 0);
            postShader->setInt("depthTexture", 1);
            postShader->setVec2("resolution",
                static_cast<float>(SCR_WIDTH),
                static_cast<float>(SCR_HEIGHT));
            postShader->setFloat("time", glfwGetTime());

            //it sets base effect toggles
            postShader->setBool("useCellShading", combUseCellShading);
            postShader->setBool("useCrosshatch", combUseCrosshatch);
            postShader->setBool("useHalftone", combUseHalftone);

            //it sets blend weights
            postShader->setFloat("cellShadingWeight", cellShadingWeight);
            postShader->setFloat("crosshatchWeight", crosshatchWeight);
            postShader->setFloat("halftoneWeight", halftoneWeight);

            //it sets Cell Shading parameters
            postShader->setInt("celLevels", cellLevels);
            postShader->setFloat("celThreshold", celThreshold);
            postShader->setBool("useOutline", useOutline);
            postShader->setFloat("outlineThickness", outlineThinkness);

            //it sets Crosshatch parameters
            postShader->setFloat("hatchScale", hatchScale);
            postShader->setFloat("hatchRotation", hatchRoation);

            //it sets Halftone parameters
            postShader->setFloat("dotScale", dotScale);

            //it sets Layered effects toggles
            postShader->setBool("layerFilmGrain", combLayerFilmGrain);
            postShader->setBool("layerDithering", combLayerDithering);
            postShader->setBool("layerPixelation", combLayerPixelation);
            postShader->setBool("layerSharpen", combLayerSharpen);
            postShader->setBool("layerSketch", combLayerSketch);
            postShader->setBool("layerOilPaint", combLayerOilPaint);
            postShader->setBool("layerWatercolor", combLayerWatercolor);
            postShader->setBool("layerRadialBlur", combLayerRadialBlur);
            postShader->setBool("layerVHS", combLayerVHS);

            //it sets Layered effects parameters
            postShader->setFloat("grainIntensity", grainIntensity);
            postShader->setFloat("grainScale", grainScale);
            postShader->setFloat("ditherScale", ditherScale);
            postShader->setBool("ordered", orderedDither);
            postShader->setFloat("pixelSize", pixelSize);
            postShader->setBool("colorReduction", colorReduction);
            postShader->setFloat("colorLevels", pixelColorLevels);
            postShader->setFloat("sharpenStrength", sharpenStrength);
            postShader->setFloat("sketchDensity", sketchDensity);
            postShader->setFloat("sketchIntensity", sketchIntensity);
            postShader->setFloat("paperTexture", paperTexture);
            postShader->setInt("brushRadius", brushRadius);
            postShader->setFloat("oilColorLevels", oilColorLevels);
            postShader->setFloat("oilEdgeStrength", oilEdgeStrength);
            postShader->setFloat("bleedAmount", bleedAmount);
            postShader->setFloat("edgeDarkening", edgeDarkening);
            postShader->setFloat("paperGrain", paperGrain);
            postShader->setFloat("colorIntensity", colorIntensity);
            postShader->setFloat("radialBlurStrength", radialBlurStrength);
            postShader->setVec2ID("radialBlurCenter", radialBlurCenter);
            postShader->setInt("radialBlurSamples", radialBlurSamples);
            postShader->setFloat("vhsGlitchIntensity", vhsGlitchIntensity);
            postShader->setFloat("vhsColorOffset", vhsColorOffset);
            postShader->setFloat("vhsNoiseIntensity", vhsNoiseIntensity);
            //it sets Spider-Verse effect toggles
            postShader->setBool("layerChromaticAberration", combLayerChromaticAberration);
            postShader->setBool("layerSpeedLines", combLayerSpeedLines);
            postShader->setBool("layerComicBorders", combLayerComicBorders);
            postShader->setBool("layerImpactFlash", combLayerImpactFlash);
            postShader->setBool("layerGlitch", combLayerGlitch);

            //it sets Spider-Verse effect parameters
            postShader->setFloat("aberrationStrength", aberrationStrength);
            postShader->setFloat("speedLineIntensity", speedLineIntensity);
            postShader->setVec2ID("speedCenter", speedCenter);
            postShader->setFloat("borderSize", borderSize);
            postShader->setFloat("impactFlash", impactFlash);
            postShader->setVec3ID("flashColor", flashColor);
            postShader->setFloat("glitchIntensity", glitchIntensity);
        }
        else {
            postShader = &postProcessBasic;
            postShader->use();
        }

        postShader->setInt("screenTexture", 0);
        postShader->setInt("depthTexture", 1);

        sceneBuffer->BindColorTexture(0);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, sceneBuffer->GetDepthTexture());

        renderScreenQuad();

        glEnable(GL_DEPTH_TEST);

        //it starts drawing ImGUI
        ImGui_ImplGlfw_NewFrame();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();

        //it creates the settings window
        ImGui::Begin("Settings");

        if (ImGui::CollapsingHeader("Lighting Controls", ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::DragFloat3("Light Position", &lightPos.x, 0.1f);
            ImGui::ColorEdit3("Light Color", &lightColor.r);
            ImGui::SliderFloat("Ambient K", &ambientK, 0.0f, 1.0f);
            ImGui::SliderFloat("DiffuseK", &diffuseK, 0.0f, 1.0f);
            ImGui::SliderFloat("SpecularK", &specularK, 0.0f, 1.0f);
            ImGui::SliderFloat("Shininess", &shininess, 2.0f, 1024.0f);
            ImGui::Text("Press B to toggle on and off Blinn-Phong");
        }

        if (ImGui::CollapsingHeader("Camera Controls")) {
            ImGui::BulletText("Right click to move camera");
            ImGui::BulletText("WASD: Move camera");
            ImGui::BulletText("Q/E: Move up/down");
            ImGui::BulletText("Shift: Speed boost");
            ImGui::BulletText("P: Toggle perspective/orthographic");
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Render Mode")) {
            const char* renderModes[] = { "Normal", "X-Ray", "Dissolve", "Hologram" };
            ImGui::Combo("Render Mode", &renderMode, renderModes, 4);

            if (renderMode == RENDER_XRAY) {
                ImGui::ColorEdit3("X-Ray Color", &xrayColor.r);
                ImGui::SliderFloat("Rim Power", &rimPower, 1.0f, 10.0f);
                ImGui::SliderFloat("Transparency", &xrayTransparency, 0.0f, 1.0f);
                ImGui::SliderFloat("Rim Intensity", &rimIntensity, 0.0f, 3.0f);
                ImGui::SliderFloat("Inner Glow", &innerGlow, 0.0f, 1.0f);
            }
            else if (renderMode == RENDER_DISSOLVE) {
                ImGui::SliderFloat("Dissolve Amount", &dissolveAmount, 0.0f, 1.0f);
                ImGui::SliderFloat("Edge Width", &dissolveEdgeWidth, 0.01f, 0.3f);
                ImGui::ColorEdit3("Edge Color", &dissolveEdgeColor.r);
                ImGui::SliderFloat("Noise Scale", &dissolveNoiseScale, 1.0f, 10.0f);
            }
            else if (renderMode == RENDER_HOLOGRAM) {
                ImGui::ColorEdit3("Holo Color", &holoColor.r);
                ImGui::SliderFloat("Scan Frequency", &scanLineFrequency, 5.0f, 50.0f);
                ImGui::SliderFloat("Scan Speed", &scanLineSpeed, 0.5f, 5.0f);
                ImGui::SliderFloat("Glitch Intensity", &glitchIntensity, 0.0f, 1.0f);
                ImGui::SliderFloat("Holo Rim Power", &holoRimPower, 1.0f, 5.0f);
                ImGui::SliderFloat("Holo Transparency", &holoTransparency, 0.0f, 1.0f);
                ImGui::SliderFloat("Flicker Speed", &flickerSpeed, 1.0f, 10.0f);
            }
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Post-Processing Effects")) {
            const char* postModes[] = { "None", "Crosshatch", "Cell Shading", "Sketch", "Oil Paint", "Watercolor", "Pixelation", "Halftone", "Bloom", "Film Grain",
        "Motion Blur", "Radial Blur", "CRT", "VHS", "ASCII Art", "Dithering", "Emboss", "Sharpen", "Combined" };
            ImGui::Combo("Post-Process Mode", &postProcessMode, postModes, 19);

            if (postProcessMode == POST_CROSSHATCH) {
                ImGui::SliderFloat("Hatch Density", &hatchScale, 0.1f, 25.0f);
                ImGui::SliderFloat("Hatch Rotation", &hatchRoation, 0.0f, 100.0f);
            }
            else if (postProcessMode == POST_CELLSHADING) {
                ImGui::SliderInt("Color Bands", &cellLevels, 2, 8);
                ImGui::SliderFloat("Threshold", &celThreshold, 0.0f, 0.5f);
                ImGui::Checkbox("Enable Outlines", &useOutline);
                if (useOutline) {
                    ImGui::SliderFloat("Outline Thickness", &outlineThinkness, 0.05f, 0.7f);
                }
            }
            else if (postProcessMode == POST_SKETCH) {
                ImGui::SliderFloat("Sketch Density", &sketchDensity, 1.0f, 20.0f);
                ImGui::SliderFloat("Sketch Intensity", &sketchIntensity, 0.1f, 2.0f);
                ImGui::SliderFloat("Paper Texture", &paperTexture, 0.0f, 1.0f);
            }
            else if (postProcessMode == POST_OILPAINT) {
                ImGui::SliderInt("Brush Radius", &brushRadius, 1, 8);
                ImGui::SliderFloat("Color Levels", &oilColorLevels, 2.0f, 16.0f);
                ImGui::SliderFloat("Edge Strength", &oilEdgeStrength, 0.0f, 1.0f);
            }
            else if (postProcessMode == POST_WATERCOLOR) {
                ImGui::SliderFloat("Bleed Amount", &bleedAmount, 0.0f, 2.0f);
                ImGui::SliderFloat("Edge Darkening", &edgeDarkening, 0.0f, 1.0f);
                ImGui::SliderFloat("Paper Grain", &paperGrain, 0.0f, 0.5f);
                ImGui::SliderFloat("Color Intensity", &colorIntensity, 0.5f, 2.0f);
            }
            else if (postProcessMode == POST_PIXELATION) {
                ImGui::SliderFloat("Pixel Size", &pixelSize, 2.0f, 32.0f);
                ImGui::Checkbox("Color Reduction", &colorReduction);
                if (colorReduction) {
                    ImGui::SliderFloat("Color Levels", &pixelColorLevels, 2.0f, 32.0f);
                }
            }
            else if (postProcessMode == POST_HALFTONE) {
                ImGui::SliderFloat("Dot Scale", &dotSize, 3.0f, 100.0f);
            }
            else if (postProcessMode == POST_BLOOM) {
                ImGui::SliderFloat("Threshold", &bloomThreshold, 0.0f, 1.0f);
                ImGui::SliderFloat("Intensity", &bloomIntensity, 0.0f, 3.0f);
                ImGui::SliderInt("Blur Passes", &bloomBlurPasses, 1, 10);
            }
            else if (postProcessMode == POST_FILMGRAIN) {
                ImGui::SliderFloat("Grain Intensity", &grainIntensity, 0.0f, 1.0f);
                ImGui::SliderFloat("Grain Scale", &grainScale, 0.5f, 5.0f);
            }
            else if (postProcessMode == POST_MOTIONBLUR) {
                ImGui::SliderFloat("Blur Strength", &motionBlurStrength, 0.0f, 1.0f);
                ImGui::SliderFloat2("Blur Direction", &motionBlurDirection.x, -1.0f, 1.0f);
            }
            else if (postProcessMode == POST_RADIALBLUR) {
                ImGui::SliderFloat("Blur Strength", &radialBlurStrength, 0.0f, 1.0f);
                ImGui::SliderFloat2("Center", &radialBlurCenter.x, 0.0f, 1.0f);
                ImGui::SliderInt("Samples", &radialBlurSamples, 4, 32);
            }
            else if (postProcessMode == POST_CRT) {
                ImGui::SliderFloat("Curvature", &crtCurvature, 0.0f, 5.0f);
                ImGui::SliderFloat("Scanline Intensity", &scanlineIntensity, 0.0f, 1.0f);
                ImGui::SliderFloat("Scanline Count", &scanlineCount, 100.0f, 1000.0f);
            }
            else if (postProcessMode == POST_VHS) {
                ImGui::SliderFloat("Glitch Intensity", &vhsGlitchIntensity, 0.0f, 1.0f);
                ImGui::SliderFloat("Color Offset", &vhsColorOffset, 0.0f, 0.02f);
                ImGui::SliderFloat("Noise Intensity", &vhsNoiseIntensity, 0.0f, 1.0f);
            }
            else if (postProcessMode == POST_ASCII) {
                ImGui::SliderFloat("Character Size", &asciiCharSize, 4.0f, 16.0f);
                ImGui::Checkbox("Use Color", &asciiUseColor);
            }
            else if (postProcessMode == POST_DITHERING) {
                ImGui::SliderFloat("Dither Scale", &ditherScale, 0.5f, 3.0f);
                ImGui::Checkbox("Ordered Dither", &orderedDither);
            }
            else if (postProcessMode == POST_EMBOSS) {
                ImGui::SliderFloat("Emboss Strength", &embossStrength, 0.0f, 3.0f);
            }
            else if (postProcessMode == POST_SHARPEN) {
                ImGui::SliderFloat("Sharpen Strength", &sharpenStrength, 0.0f, 3.0f);
            }
            else if (postProcessMode == POST_COMBINED) {
                ImGui::Text("Combined Effects");
                ImGui::Separator();

                //it shows master toggles
                ImGui::Text("Enable Effects:");
                ImGui::Checkbox("Cell Shading##comb", &combUseCellShading);
                ImGui::Checkbox("Crosshatch##comb", &combUseCrosshatch);
                ImGui::Checkbox("Halftone##comb", &combUseHalftone);
                ImGui::Separator();

                //it shows blend weights
                ImGui::Text("Blend Weights:");
                ImGui::SliderFloat("Cell Weight", &cellShadingWeight, 0.0f, 1.0f);
                ImGui::SliderFloat("Cross Weight", &crosshatchWeight, 0.0f, 1.0f);
                ImGui::SliderFloat("Half Weight", &halftoneWeight, 0.0f, 1.0f);

                //it normalizes the weights
                if (ImGui::Button("Normalize Weights")) {
                    float total = cellShadingWeight + crosshatchWeight + halftoneWeight;
                    if (total > 0.0f) {
                        cellShadingWeight /= total;
                        crosshatchWeight /= total;
                        halftoneWeight /= total;
                    }
                }
                ImGui::Separator();

                //it shows Cell Shading controls
                if (combUseCellShading) {
                    ImGui::Text("Cell Shading:");
                    ImGui::SliderInt("Cel Levels##comb", &cellLevels, 2, 10);
                    ImGui::SliderFloat("Cel Threshold##comb", &celThreshold, 0.0f, 0.5f);
                    ImGui::Checkbox("Use Outline##comb", &useOutline);
                    if (useOutline) {
                        ImGui::SliderFloat("Outline Thickness##comb", &outlineThinkness, 0.01f, 1.0f);
                    }
                }

                //it shows Crosshatch controls
                if (combUseCrosshatch) {
                    ImGui::Separator();
                    ImGui::Text("Crosshatch:");
                    ImGui::SliderFloat("Hatch Scale##comb", &hatchScale, 0.1f, 5.0f);
                    ImGui::SliderFloat("Hatch Rotation##comb", &hatchRoation, -180.0f, 180.0f);
                }

                //it shows Halftone controls
                if (combUseHalftone) {
                    ImGui::Separator();
                    ImGui::Text("Halftone:");
                    ImGui::SliderFloat("Dot Scale##comb", &dotScale, 0.01f, 1.0f);
                }

                //it shows preset buttons
                ImGui::Separator();
                ImGui::Text("Presets:");
                if (ImGui::Button("Comic Book")) {
                    combUseCellShading = true;
                    combUseCrosshatch = true;
                    combUseHalftone = false;
                    cellShadingWeight = 0.6f;
                    crosshatchWeight = 0.4f;
                    halftoneWeight = 0.0f;
                    useOutline = true;
                    outlineThinkness = 0.3f;
                }
                ImGui::SameLine();
                if (ImGui::Button("Newspaper")) {
                    combUseCellShading = false;
                    combUseCrosshatch = true;
                    combUseHalftone = true;
                    cellShadingWeight = 0.0f;
                    crosshatchWeight = 0.5f;
                    halftoneWeight = 0.5f;
                    dotScale = 0.15f;
                }
                ImGui::SameLine();
                if (ImGui::Button("All Effects")) {
                    combUseCellShading = true;
                    combUseCrosshatch = true;
                    combUseHalftone = true;
                    cellShadingWeight = 0.33f;
                    crosshatchWeight = 0.33f;
                    halftoneWeight = 0.34f;
                }
                ImGui::Separator();
                ImGui::Separator();
                ImGui::Text("--- Layer Additional Effects ---");
                ImGui::Text("(Applied on top of combined base)");
                ImGui::Separator();

                //it shows Film Grain layer
                ImGui::Checkbox("Layer Film Grain", &combLayerFilmGrain);
                if (combLayerFilmGrain) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Grain Intensity##layer", &grainIntensity, 0.0f, 1.0f);
                    ImGui::SliderFloat("Grain Scale##layer", &grainScale, 0.5f, 5.0f);
                    ImGui::Unindent();
                }

                //it shows Dithering layer
                ImGui::Checkbox("Layer Dithering", &combLayerDithering);
                if (combLayerDithering) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Dither Scale##layer", &ditherScale, 0.5f, 3.0f);
                    ImGui::Checkbox("Ordered Dither##layer", &orderedDither);
                    ImGui::Unindent();
                }

                //it shows Pixelation layer
                ImGui::Checkbox("Layer Pixelation", &combLayerPixelation);
                if (combLayerPixelation) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Pixel Size##layer", &pixelSize, 2.0f, 32.0f);
                    ImGui::Checkbox("Color Reduction##layer", &colorReduction);
                    if (colorReduction) {
                        ImGui::SliderFloat("Color Levels##layer", &pixelColorLevels, 2.0f, 32.0f);
                    }
                    ImGui::Unindent();
                }

                //it shows Sharpen layer
                ImGui::Checkbox("Layer Sharpen", &combLayerSharpen);
                if (combLayerSharpen) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Sharpen Strength##layer", &sharpenStrength, 0.0f, 3.0f);
                    ImGui::Unindent();
                }

                //it shows Sketch layer
                ImGui::Checkbox("Layer Sketch", &combLayerSketch);
                if (combLayerSketch) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Sketch Density##layer", &sketchDensity, 1.0f, 20.0f);
                    ImGui::SliderFloat("Sketch Intensity##layer", &sketchIntensity, 0.1f, 2.0f);
                    ImGui::SliderFloat("Paper Texture##layer", &paperTexture, 0.0f, 1.0f);
                    ImGui::Unindent();
                }

                //it shows Oil Paint layer
                ImGui::Checkbox("Layer Oil Paint", &combLayerOilPaint);
                if (combLayerOilPaint) {
                    ImGui::Indent();
                    ImGui::SliderInt("Brush Radius##layer", &brushRadius, 1, 8);
                    ImGui::SliderFloat("Color Levels##oillayer", &oilColorLevels, 2.0f, 16.0f);
                    ImGui::SliderFloat("Edge Strength##layer", &oilEdgeStrength, 0.0f, 1.0f);
                    ImGui::Unindent();
                }

                //it shows Watercolor layer
                ImGui::Checkbox("Layer Watercolor", &combLayerWatercolor);
                if (combLayerWatercolor) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Bleed Amount##layer", &bleedAmount, 0.0f, 2.0f);
                    ImGui::SliderFloat("Edge Darkening##layer", &edgeDarkening, 0.0f, 1.0f);
                    ImGui::SliderFloat("Paper Grain##layer", &paperGrain, 0.0f, 0.5f);
                    ImGui::SliderFloat("Color Intensity##layer", &colorIntensity, 0.5f, 2.0f);
                    ImGui::Unindent();
                }

                //it shows Radial Blur layer
                ImGui::Checkbox("Layer Radial Blur", &combLayerRadialBlur);
                if (combLayerRadialBlur) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Blur Strength##layer", &radialBlurStrength, 0.0f, 1.0f);
                    ImGui::SliderFloat2("Center##layer", &radialBlurCenter.x, 0.0f, 1.0f);
                    ImGui::SliderInt("Samples##layer", &radialBlurSamples, 4, 32);
                    ImGui::Unindent();
                }

                //it shows VHS layer
                ImGui::Checkbox("Layer VHS Effect", &combLayerVHS);
                if (combLayerVHS) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Glitch Intensity##layer", &vhsGlitchIntensity, 0.0f, 1.0f);
                    ImGui::SliderFloat("Color Offset##layer", &vhsColorOffset, 0.0f, 0.02f);
                    ImGui::SliderFloat("Noise Intensity##layer", &vhsNoiseIntensity, 0.0f, 1.0f);
                    ImGui::Unindent();
                }
                ImGui::Separator();
                ImGui::Text("--- Spider-Verse Effects ---");
                ImGui::Separator();

                ImGui::Checkbox("Layer Chromatic Aberration", &combLayerChromaticAberration);
                if (combLayerChromaticAberration) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Aberration Strength##layer", &aberrationStrength, 0.0f, 0.01f);
                    ImGui::Unindent();
                }

                ImGui::Checkbox("Layer Speed Lines", &combLayerSpeedLines);
                if (combLayerSpeedLines) {
                    ImGui::Indent();
                    ImGui::Text("Speed Line Intensity: %.2f (auto)", speedLineIntensity);
                    ImGui::Text("Increases with swing speed");
                    ImGui::Unindent();
                }

                ImGui::Checkbox("Layer Comic Borders", &combLayerComicBorders);
                if (combLayerComicBorders) {
                    ImGui::Indent();
                    ImGui::SliderFloat("Border Size##layer", &borderSize, 0.01f, 0.1f);
                    ImGui::Unindent();
                }

                ImGui::Checkbox("Layer Impact Flash", &combLayerImpactFlash);
                if (combLayerImpactFlash) {
                    ImGui::Indent();
                    ImGui::Text("Flash Intensity: %.2f (auto)", impactFlash);
                    ImGui::ColorEdit3("Flash Color##layer", &flashColor.r);
                    ImGui::Text("Triggers when hitting buildings");
                    ImGui::Unindent();
                }

                ImGui::Checkbox("Layer Glitch", &combLayerGlitch);
                if (combLayerGlitch) {
                    ImGui::Indent();
                    ImGui::Text("Glitch Intensity: %.2f (auto)", glitchIntensity);
                    if (ImGui::Button("Trigger Glitch Transition")) {
                        glitchTransitionActive = true;
                        glitchTransitionTimer = GLITCH_TRANSITION_DURATION;
                    }
                    ImGui::Unindent();
                }

                ImGui::Separator();
                ImGui::Text("Spider-Verse Preset Buttons:");

                if (ImGui::Button("Full Spider-Verse")) {
                    combLayerChromaticAberration = true;
                    combLayerSpeedLines = true;
                    combLayerComicBorders = true;
                    combLayerImpactFlash = true;
                    combLayerGlitch = false;
                    combUseCellShading = true;
                    combUseCrosshatch = false;
                    combUseHalftone = true;
                    aberrationStrength = 0.005f;
                    borderSize = 0.025f;
                }

                ImGui::SameLine();
                if (ImGui::Button("Subtle Spider-Verse")) {
                    combLayerChromaticAberration = true;
                    combLayerSpeedLines = false;
                    combLayerComicBorders = true;
                    combLayerImpactFlash = true;
                    combLayerGlitch = false;
                    aberrationStrength = 0.002f;
                    borderSize = 0.015f;
                }

                ImGui::SameLine();
                if (ImGui::Button("Glitch Dimension")) {
                    combLayerChromaticAberration = true;
                    combLayerSpeedLines = false;
                    combLayerComicBorders = false;
                    combLayerImpactFlash = false;
                    combLayerGlitch = true;
                    glitchTransitionActive = true;
                    glitchTransitionTimer = GLITCH_TRANSITION_DURATION * 2.0f;
                }
            }
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Model Controls")) {
            ImGui::Checkbox("Model Rotation Follows Mouse", &modelFallowsMouse);
            if (modelFallowsMouse) {
                ImGui::SliderFloat("Rotation Speed", &modelTrackingSpeed, 0.1f, 20.0f);
            }
            ImGui::Checkbox("Model Position Follows Mouse", &modelPositionFollowsMouse);
            if (modelPositionFollowsMouse) {
                ImGui::SliderFloat("Move Speed", &modelMoveSpeed, 0.1f, 10.0f);
            }
            ImGui::Text("Press M to toggle mouse rotation");
            ImGui::Text("Press N to toggle mouse position");
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Web-Slinging System")) {
            ImGui::Text("Web-Slinging Controls");
            ImGui::Text("Left Click: Shoot Web");
            ImGui::Text("SPACE: Release Web");
            ImGui::Text("W/S: Pull In/Let Out Rope");
            ImGui::Text("A/D: Swing Left/Right");
            if (isSwinging) {
                ImGui::Text("STATUS: SWINGING!");
                ImGui::Text("Swing Length: %.2f", swingLength);
                ImGui::Text("Velocity: (%.2f, %.2f, %.2f)",
                    spiderManVelocity.x, spiderManVelocity.y, spiderManVelocity.z);
            }
            else {
                ImGui::Text("STATUS: Free Movement");
            }
            ImGui::ColorEdit3("Web Color", &webColor.r);
            ImGui::SliderFloat("Web Lifetime", &WEB_MAX_LIFETIME, 1.0f, 10.0f);
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Environment")) {
            ImGui::Text("Skybox Controls");
            const char* skyboxNames[] = { "Day", "Night" };
            ImGui::Combo("Skybox Texture", &currentSkyboxIndex, skyboxNames, skyboxTextures.size());

            ImGui::Separator();
            ImGui::Text("Model Controls");
            const char* modelNames[] = { "Spider-Man", "Jeff", "Spider-Bot", "MOON", "BlackSpiderman",
                                         "IronSpider", "ManSpider", "SpookyJeff", "Spidermech" };
            if (ImGui::Combo("Select Model", &currentModelIndex, modelNames, models.size())) {
                currentModelPos = glm::vec3(0.0f, -1.0f, 0.0f);
            }

            ImGui::Separator();
            ImGui::Text("=== City Generation Controls ===");
            ImGui::Separator();

            //it shows city size control
            if (ImGui::SliderInt("City Grid Size", &citySizeGrid, 3, 15)) {
                //it updates the city size (will apply on next regeneration)
                city->SetCitySize(citySizeGrid);
            }
            ImGui::Text("Grid: %dx%d (max %d buildings)", citySizeGrid, citySizeGrid, citySizeGrid * citySizeGrid);

            ImGui::Separator();
            ImGui::Text("Building Height Range:");

            //it shows building height controls
            bool heightChanged = false;
            if (ImGui::SliderFloat("Min Height", &minBuildingHeight, 5.0f, 50.0f)) {
                //it makes sure min doesn't exceed max
                if (minBuildingHeight > maxBuildingHeight - 5.0f) {
                    minBuildingHeight = maxBuildingHeight - 5.0f;
                }
                heightChanged = true;
            }

            if (ImGui::SliderFloat("Max Height", &maxBuildingHeight, 20.0f, 150.0f)) {
                //it makes sure max doesn't go below min
                if (maxBuildingHeight < minBuildingHeight + 5.0f) {
                    maxBuildingHeight = minBuildingHeight + 5.0f;
                }
                heightChanged = true;
            }

            if (heightChanged) {
                city->SetBuildingHeightRange(minBuildingHeight, maxBuildingHeight);
            }

            ImGui::Separator();
            ImGui::Text("Building Vertical Position:");

            //it shows Y offset control
            if (ImGui::SliderFloat("Y Offset", &buildingYOffset, -20.0f, 5.0f)) {
                city->SetBuildingYOffset(buildingYOffset);
            }
            ImGui::Text("(Negative = lower buildings)");

            ImGui::Separator();

            //it shows preset buttons
            ImGui::Text("Quick Presets:");
            if (ImGui::Button("Small City (5x5)")) {
                citySizeGrid = 5;
                minBuildingHeight = 10.0f;
                maxBuildingHeight = 40.0f;
                buildingYOffset = -5.0f;
                city->SetCitySize(citySizeGrid);
                city->SetBuildingHeightRange(minBuildingHeight, maxBuildingHeight);
                city->SetBuildingYOffset(buildingYOffset);
                city->Generate();
            }
            ImGui::SameLine();
            if (ImGui::Button("Medium City (8x8)")) {
                citySizeGrid = 8;
                minBuildingHeight = 15.0f;
                maxBuildingHeight = 60.0f;
                buildingYOffset = -5.0f;
                city->SetCitySize(citySizeGrid);
                city->SetBuildingHeightRange(minBuildingHeight, maxBuildingHeight);
                city->SetBuildingYOffset(buildingYOffset);
                city->Generate();
            }

            if (ImGui::Button("Large City (12x12)")) {
                citySizeGrid = 12;
                minBuildingHeight = 20.0f;
                maxBuildingHeight = 80.0f;
                buildingYOffset = -5.0f;
                city->SetCitySize(citySizeGrid);
                city->SetBuildingHeightRange(minBuildingHeight, maxBuildingHeight);
                city->SetBuildingYOffset(buildingYOffset);
                city->Generate();
            }
            ImGui::SameLine();
            if (ImGui::Button("Skyscraper City")) {
                citySizeGrid = 10;
                minBuildingHeight = 40.0f;
                maxBuildingHeight = 120.0f;
                buildingYOffset = -10.0f;
                city->SetCitySize(citySizeGrid);
                city->SetBuildingHeightRange(minBuildingHeight, maxBuildingHeight);
                city->SetBuildingYOffset(buildingYOffset);
                city->Generate();
            }

            ImGui::Separator();

            //it shows regenerate button
            if (ImGui::Button("Regenerate City")) {
                city->Generate();
            }
            ImGui::SameLine();
            ImGui::Text("Buildings: %d", (int)city->GetBuildings().size());

            //it shows current stats
            ImGui::Separator();
            ImGui::Text("Current Settings:");
            ImGui::BulletText("Grid: %dx%d", citySizeGrid, citySizeGrid);
            ImGui::BulletText("Heights: %.1f - %.1f units", minBuildingHeight, maxBuildingHeight);
            ImGui::BulletText("Y Offset: %.1f units", buildingYOffset);
            ImGui::BulletText("Total Buildings: %d", (int)city->GetBuildings().size());
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Traffic Controls")) {
            if (ImGui::Checkbox("Show Traffic", &showTraffic)) {
                traffic->SetTrafficVisible(showTraffic);
            }

            ImGui::Text("Dissolve Status:");
            if (traffic->IsDissolveComplete()) {
                if (showTraffic) {
                    ImGui::Text("Fully Visible");
                }
                else {
                    ImGui::Text("Fully Dissolved");
                }
            }
            else {
                ImGui::Text("Animating...");
            }

           // ImGui::Text("Press T to toggle traffic");
        }
        ImGui::Separator();

        if (ImGui::CollapsingHeader("Mini-Map Controls")) {
            ImGui::Checkbox("Show Mini-Map", &showMinimap);

            if (showMinimap) {
                ImGui::SliderFloat("Zoom Level", &minimapZoom, 20.0f, 350.0f);
                ImGui::Text("Controls:");
                ImGui::BulletText("Red marker = Spider-Man");
                ImGui::BulletText("Gray blocks = Buildings");
                ImGui::BulletText("TAB: Toggle on/off");

                ImGui::Separator();
                ImGui::Text("Mini-Map View:");

                ImGui::Image(
                    (void*)(intptr_t)minimapBuffer->GetColorTexture(),
                    ImVec2(250, 250),
                    ImVec2(0, 1),
                    ImVec2(1, 0)
                );
            }
        }

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Performance Metrics")) {
            ImGui::Text("=== Frame Statistics ===");
            ImGui::Separator();

            if (fps >= 60.0f) {
                ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "FPS: %.1f", fps);
            }
            else if (fps >= 30.0f) {
                ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "FPS: %.1f", fps);
            }
            else {
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "FPS: %.1f", fps);
            }

            ImGui::Text("Frame Time: %.2f ms", deltaTime * 1000.0f);
            ImGui::Text("Min FPS: %.1f", minFPS);
            ImGui::Text("Max FPS: %.1f", maxFPS);
            ImGui::Text("Avg FPS: %.1f", avgFPS);

            ImGui::Separator();
            ImGui::Text("=== Scene Statistics ===");
            ImGui::Separator();

            ImGui::Text("Active Webs: %d", (int)activeWebs.size());
            ImGui::Text("Buildings: %d", (int)city->GetBuildings().size());
            ImGui::Text("Models Loaded: %d", (int)models.size());

            ImGui::Separator();
            ImGui::Text("=== Camera Info ===");
            ImGui::Separator();

            ImGui::Text("Position: (%.1f, %.1f, %.1f)", cameraPos.x, cameraPos.y, cameraPos.z);
            ImGui::Text("Front: (%.2f, %.2f, %.2f)", cameraFront.x, cameraFront.y, cameraFront.z);
            ImGui::Text("FOV: %.1f", fov);
            ImGui::Text("Yaw: %.1f  Pitch: %.1f", yaw, pitch);

            ImGui::Separator();
            ImGui::Text("=== Spider-Man Status ===");
            ImGui::Separator();

            ImGui::Text("Model Position: (%.1f, %.1f, %.1f)",
                currentModelPos.x, currentModelPos.y, currentModelPos.z);

            if (isSwinging) {
                ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "STATUS: SWINGING!");
                ImGui::Text("Swing Length: %.2f m", swingLength);
                float speed = glm::length(spiderManVelocity);
                ImGui::Text("Velocity: %.2f m/s", speed);
                ImGui::Text("Velocity Vector: (%.2f, %.2f, %.2f)",
                    spiderManVelocity.x, spiderManVelocity.y, spiderManVelocity.z);
                ImGui::Text("Anchor Point: (%.1f, %.1f, %.1f)",
                    swingAnchor.x, swingAnchor.y, swingAnchor.z);
            }
            else {
                ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "STATUS: Free Movement");
            }

            ImGui::Separator();
            if (ImGui::Button("Reset Min/Max FPS")) {
                minFPS = 999.0f;
                maxFPS = 0.0f;
            }
        }
        //it renders text overlays on top of everything
        for (auto& overlay : textOverlays) {
            float alpha = 1.0f - (overlay.lifetime / overlay.maxLifetime);

            float screenX = overlay.position.x * SCR_WIDTH;
            float screenY = overlay.position.y * SCR_HEIGHT;

            ImGui::SetNextWindowPos(ImVec2(screenX, screenY), ImGuiCond_Always);
            ImGui::SetNextWindowBgAlpha(0.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));

            std::string windowName = "Overlay##" + std::to_string((size_t)&overlay);
            ImGui::Begin(windowName.c_str(), nullptr,
                ImGuiWindowFlags_NoTitleBar |
                ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoInputs);

            ImGui::SetWindowFontScale(overlay.scale);

            ImVec4 textColor(overlay.color.r, overlay.color.g, overlay.color.b, alpha);
            ImVec4 outlineColor(0.0f, 0.0f, 0.0f, alpha);

            ImGui::SetCursorPos(ImVec2(2, 2));
            ImGui::TextColored(outlineColor, "%s", overlay.text.c_str());
            ImGui::SetCursorPos(ImVec2(0, 0));
            ImGui::TextColored(textColor, "%s", overlay.text.c_str());

            ImGui::End();
            ImGui::PopStyleVar(2);
        }
        if (ImGui::CollapsingHeader("Fog Controls")) {
            ImGui::Checkbox("Enable Fog", &useFog);

            if (useFog) {
                ImGui::ColorEdit3("Fog Color", &fogColor.r);
                ImGui::SliderFloat("Fog Start Distance", &fogStart, 0.0f, 100.0f);
                ImGui::SliderFloat("Fog End Distance", &fogEnd, 50.0f, 500.0f);

                const char* fogTypes[] = { "Linear", "Exponential", "Exponential²" };
                ImGui::Combo("Fog Type", &fogType, fogTypes, 3);

                if (fogType > 0) {
                    ImGui::SliderFloat("Fog Density", &fogDensity, 0.001f, 0.1f);
                }

                ImGui::Separator();
                ImGui::Text("Presets:");
                if (ImGui::Button("Clear Day")) {
                    fogColor = glm::vec3(0.7f, 0.8f, 0.9f);
                    fogStart = 100.0f;
                    fogEnd = 300.0f;
                }
                ImGui::SameLine();
                if (ImGui::Button("Foggy Morning")) {
                    fogColor = glm::vec3(0.6f, 0.65f, 0.7f);
                    fogStart = 20.0f;
                    fogEnd = 100.0f;
                }
                ImGui::SameLine();
                if (ImGui::Button("Heavy Fog")) {
                    fogColor = glm::vec3(0.5f, 0.5f, 0.5f);
                    fogStart = 5.0f;
                    fogEnd = 50.0f;
                }
            }
        }

        ImGui::End();

        //it renders IMGUI elements using OpenGL
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        //it swaps buffers and polls IO events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    //it de-allocates all resources
    delete floorMesh;

    glDeleteVertexArrays(1, &skyboxVAO);
    glDeleteBuffers(1, &skyboxVBO);

    delete sceneBuffer;
    delete minimapBuffer;
    glDeleteVertexArrays(1, &quadVAO);
    glDeleteBuffers(1, &quadVBO);

    for (auto model : models) {
        delete model;
    }

    delete traffic;
    delete city;

    //it terminates GLFW
    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);

    //it resizes the framebuffer
    if (sceneBuffer) {
        sceneBuffer->Resize(width, height);
    }
}

//it processes all input
void processInput(GLFWwindow* window, myLib::CityGenerator* city)
{
    static bool pKeyWasPressed = false;

    //it tests if the user pressed b and if they did and blinnKeyPressed is false then it sets blinn to be the opposite value and 
    //sets blinnKeyPressed to be true 
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS && !blinnKeyPressed)
    {
        blinn = !blinn;
        blinnKeyPressed = true;
    }
    //it tests if the b key was released and if it was then it sets blinnKeyPressed to be false
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_RELEASE)
    {
        blinnKeyPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS && !pKeyWasPressed) //it tests if the user pressed p and also if the pKeyWasPressed is false and if it is then it sets 
        //isPerspective to the opposite and also sets pKeyWasPressed to be true 
    {
        isPerspective = !isPerspective;
        pKeyWasPressed = true;
    }
    else if (glfwGetKey(window, GLFW_KEY_P) == GLFW_RELEASE) //if the p key is released it sets the pKeyWasPressed to false
    {
        pKeyWasPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float cameraSpeed = static_cast<float>(2.5 * deltaTime); //it sets the speed of the camera 

    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) //it tests if the user pressed left shift and if they did then it sets the camera speed to be itself times 2 
        cameraSpeed *= 2.0f;

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) //it tests if the user pressed q and if they did then it sets camera position to be the value of camera position subtract itself and the 
        //value of cameraUp times camera speed to make it go down
        cameraPos -= cameraUp * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)//it tests if the user pressed e and if they did then it sets camera position to be the value of camera position add itself and the 
        //value of cameraUp times camera speed to make it go up 
        cameraPos += cameraUp * cameraSpeed;

    if (!isSwinging) //it tests if isSwinging is false and if it is then it allows the user to move the camera with WASD 
    {
        glm::vec3 previousPos = cameraPos;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            cameraPos += cameraSpeed * cameraFront;
           // cameraPos = city->ResolveCollision(cameraPos, previousPos); //it checks the collision
        }

        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            cameraPos -= cameraSpeed * cameraFront;
           // cameraPos = city->ResolveCollision(cameraPos, previousPos);
        }

        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
            //cameraPos = city->ResolveCollision(cameraPos, previousPos);
        }

        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
            //cameraPos = city->ResolveCollision(cameraPos, previousPos);
        }
        //it checks collision with buildings and triggers impact flash
        glm::vec3 newPos = city->ResolveCollision(cameraPos, previousPos);
        if (newPos != cameraPos) {
            if (!impactFreezeActive) {
                impactFreezeActive = true;
                impactFreezeTimer = IMPACT_FREEZE_DURATION;
                createTextOverlay("WHAM!", glm::vec2(0.5f, 0.5f),
                    glm::vec3(1.0f, 0.3f, 0.0f), 0.5f, 4.0f);
            }
        }
        cameraPos = newPos;
    }

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2) == GLFW_PRESS) //it tests if the the right mouse or mouse button 2 is pressed and if that is true
        //then it goes through some logic and more tests to see if it will lock or unlock the mouse 
    {
        if (!rightMousePressed) //if rightMousePressed is false then it sets firstMouse and rightMousePressed to be true
        {
            firstMouse = true;
            rightMousePressed = true;
        }
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //it locks the mouse 
    }
    else //if rightMousePressed is not true then it tests if it is true 
    {
        if (rightMousePressed) //it tests if rightMousePressed is true and if it is it sets it to false
        {
            rightMousePressed = false;
        }
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL); //it unlocks the mouse 
    }

    static bool mKeyWasPressed = false;

    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS && !mKeyWasPressed) {
        modelFallowsMouse = !modelFallowsMouse;
        mKeyWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_RELEASE) {
        mKeyWasPressed = false;
    }

    static bool nKeyWasPressed = false;

    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS && !nKeyWasPressed) {
        modelPositionFollowsMouse = !modelPositionFollowsMouse;
        nKeyWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_RELEASE) {
        nKeyWasPressed = false;
    }

    //it releases web with spacebar
    static bool releaseKeyWasPressed = false;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !releaseKeyWasPressed) {
        isSwinging = false;
        spiderManVelocity = glm::vec3(0.0f);
        releaseKeyWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE) {
        releaseKeyWasPressed = false;
    }
    //it toggles minimap with TAB key
    static bool tabKeyWasPressed = false;
    if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS && !tabKeyWasPressed) {
        showMinimap = !showMinimap;
        std::cout << "Mini-map toggled: " << (showMinimap ? "ON" : "OFF") << std::endl;
        tabKeyWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_RELEASE) {
        tabKeyWasPressed = false;
    }
}

//it is called whenever the mouse moves
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    mouseWorldPos.x = (xpos / SCR_WIDTH) * 2.0f - 1.0f;
    mouseWorldPos.y = -((ypos / SCR_HEIGHT) * 2.0f - 1.0f);

    if (!rightMousePressed) //it tests if rightMousePressed is not true and if that is right then it sets lastX to xpos, lastY to ypos and
        //then returns due to the mouse being used for the menu and not moving 
    {
        lastX = xpos;
        lastY = ypos;
        return;
    }

    if (firstMouse) //it tests if firstMouse is true and if it is then it sets lastX to xpos, lastY to ypos and sets firstMouse to be false
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; //it is reversed since y-coordinates go from bottom to top
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f; //it is the sensitivity value
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    //it makes sure that when pitch is out of bounds, screen doesn't get flipped
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

//it is called whenever the mouse scroll wheel scrolls
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    fov -= (float)yoffset; //it sets the fov to make a zoom with the mouse 
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 120.0f)
        fov = 120.0f;
}

*/
