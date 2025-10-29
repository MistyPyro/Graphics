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




void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;
bool blinn = false; //sets the blinn bool to flase at the start 
bool blinnKeyPressed = false; //sets and makes the blinnKeyPressed to false
bool rightMousePressed = false; //sets and makes the rightMousePressed bool to be false at the start 

bool wireFrameMode = false;
int shadingMode = 2;

void processInput(GLFWwindow* window);



// camera
// the cameras pos front and up all set as vec3
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f); 
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

bool firstMouse = true; //setting the firstMouse to be true 
bool isPerspective = true; //setting the isPerspective to be true 
float yaw = -90.0f;	
// yaw is initialized to -90.0 degrees since a yaw of 0.0 results in a direction vector pointing to the right so we initially rotate a bit to the left.
float pitch = 0.0f;
float lastX = 800.0f / 2.0;
float lastY = 600.0 / 2.0;
float fov = 60.0f;

// timing
float deltaTime = 0.0f;	// time between current frame and last frame
float lastFrame = 0.0f;

// lighting
glm::vec3 lightPos(1.2f, 1.0f, 2.0f); //creaste a vec3 for the lights potion ans sets it 
glm::vec3 lightColor(1.0f, 0.0f, 0.0f); //creastes a vec3 for the light and sets it to be red 
float ambientK = 1.0f; //creastes a float for ambient and sets it to 1 
float diffuseK = 1.0f; //creates a float for diffuse and sets it to 1
float specularK = 1.0f; //creates a float for specualr and sets it to 1 
float shininess = 2.0f; //creates a flaot for shininess and sets it to be 2
int planeSubdiv = 10;
int sphereSeg = 32;
int cylinderSeg = 32;
float sphereRadius = 0.5f;
float cylinderHeight = 1.0f;
float cylinderRaduis = 0.3f;
float torusMainRaduis = 1.0f;
float torusRadius = 0.3f;
int torusMainSeg = 32;
int torusSeg = 16;
bool renderAsPoints = false;
GLuint renderAsPointsLoc;


myLib::Mesh* createPlaneMeshPtr(int subdivisions)
{
    myLib::MeshData data = myLib::createPlane(2.0f, 2.0f, subdivisions);
    return new myLib::Mesh(data);
}

myLib::Mesh* createSphereMeshPtr(float radius, int segments) {
    myLib::MeshData data = myLib::createSphere(radius, segments);
    return new myLib::Mesh(data);
}

myLib::Mesh* createCylinderMeshPtr(float height, float radius, int segments) {
    myLib::MeshData data = myLib::createCylinder(height, radius, segments);
    return new myLib::Mesh(data);
}
myLib::Mesh* createTorusMeshPtr(float mainRadius, float radius, int mainSegment, int segment) {
    myLib::MeshData data = myLib::createTorus(mainRadius, radius, mainSegment, segment);
    return new myLib::Mesh(data);
}

int main()
{
   
    // glfw: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
   

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    // --------------------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
  

    // tell GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    //it initializes the ImGUI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init();

    // configure global opengl state
    // -----------------------------
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // build and compile our shader program
    // ------------------------------------
    Shader ourShader("assets/vertexShader.vert", "assets/fragmentShader.frag");
    Shader lightingShader("assets/basic_lighting.vert", "assets/basic_lighting.frag");
    Shader lightCubeShader("assets/light_cube.vert", "assets/light_cube.frag");
    Shader ProGen("assets/Vertex.vert", "assets/Fragment.frag");

    //Texture2D texture1("assets/textures/Homer.png", GL_LINEAR, GL_REPEAT); //sends/uses the texture to tne texutre cpp and header to be set/constructed 
    Texture2D texture1("assets/textures/Homer.png", GL_LINEAR, GL_CLAMP_TO_EDGE);

    myLib::Mesh* planeMesh = createPlaneMeshPtr(planeSubdiv);
    myLib::Mesh* sphereMesh = createSphereMeshPtr(sphereRadius, sphereSeg);
    myLib::Mesh* cylinderMesh = createCylinderMeshPtr(cylinderHeight, cylinderRaduis, cylinderSeg);
    myLib::Mesh* torusMesh = createTorusMeshPtr(torusMainRaduis, torusRadius, torusMainSeg, torusSeg);

    myLib::MeshData lightSphereMeshData = myLib::createSphere(0.2f, 16);
    myLib::Mesh lightShpereMesh(lightSphereMeshData);

   /* myLib::MeshData planeMeshData = myLib::createPlane(2.0f, 2.0f, 10);
    myLib::Mesh planeMesh(planeMeshData);

    myLib::MeshData sphereMeshData = myLib::createSphere(0.5f, 32);
    myLib::Mesh sphereMesh(sphereMeshData);

    myLib::MeshData cylinderMeshData = myLib::createCylinder(1.0f, 0.3f, 32);
    myLib::Mesh cylinderMesh(cylinderMeshData);

    myLib::MeshData lightSphereMeshData = myLib::createSphere(0.2f, 16);
    myLib::Mesh lightShpereMesh(lightSphereMeshData);
    */

    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------
   /* float vertices[] = {
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
    };*/
    // set up vertex data (and buffer(s)) and configure vertex attributes with texture coords 
   // ------------------------------------------------------------------
    /*float vertices[] = {
        // Positions          // Normals           // Texture Coords
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f
    };*/



    // world space positions of our cubes tempery until made random later 
    /*glm::vec3 cubePositions[] = {
        glm::vec3(0.0f,  0.0f,  0.0f),
        glm::vec3(2.0f,  5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3(2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f,  3.0f, -7.5f),
        glm::vec3(1.3f, -2.0f, -2.5f),
        glm::vec3(1.5f,  2.0f, -2.5f),
        glm::vec3(1.5f,  0.2f, -1.5f),
        glm::vec3(-1.3f,  1.0f, -1.5f),
        glm::vec3(2.0f,  0.63f,  -0.1f),
        glm::vec3(7.0f,  15.0f, -25.0f),
        glm::vec3(-1.5f, -7.2f, 2.5f),
        glm::vec3(-8.8f, 0.0f, 5.53f),
        glm::vec3(2.4f, -8.4f, -3.5f),
        glm::vec3(-1.7f,  1.0f, -1.5f),
        glm::vec3(1.3f, -7.0f, -2.5f),
        glm::vec3(1.5f,  2.0f, -2.5f),
        glm::vec3(2.5f,  2.2f, -1.5f),
        glm::vec3(-2.3f,  3.0f, -4.5f)
    };
    for (int i = 0; i < 20; i++) //loops 20 times and "creates" cubes at random postions in the range of -20 to 20 in the space for x,y,z each  
    {
        cubePositions[i] = glm::vec3(
            ew::RandomRange(-20.0f, 20.0f),
            ew::RandomRange(-20.0f, 20.0f),
            ew::RandomRange(-20.0f, 20.0f)
        );
    }

    unsigned int VBO, VAO, cubeVAO; //sets the usined int of the VBO, VAO, and cubeVAO
    glGenVertexArrays(1, &VAO);
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &VBO);

    //binds the VBO and the array buffer and also uses the vertices with GL static draw
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
   
    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
   
    // texture coord attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
   
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // load and create a texture 
    // -------------------------
    Texture2D texture1("assets/textures/Homer.png", GL_LINEAR, GL_REPEAT); //sends/uses the texture to tne texutre cpp and header to be set/constructed 
    Texture2D texture2("assets/textures/RainGreen.png", GL_LINEAR, GL_REPEAT);

    ourShader.use();
    ourShader.setInt("texture1", 0);
    ourShader.setInt("texture2", 1);

//loops throught all 20 of the cubes and generates a random scale in the range of 0.5 and 5.5 
    float cubeScales[20];
    for (int i = 0; i < 20; i++) {
        cubeScales[i] = ew::RandomRange(0.5f, 5.5f);
    }

    //set the VAO and all it needs for the light cube 
    unsigned int lightCubeVAO;
    glGenVertexArrays(1, &lightCubeVAO);
    glBindVertexArray(lightCubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);*/



    // render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {
        // per-frame time logic
        // --------------------
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // input
       // -----
        processInput(window);

        // render
       // ------
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        // pass projection matrix to shader (note that in this case it could change every frame)
        glm::mat4 projection;
        if (isPerspective) //check if isPrepecive is true and if it si then it sets it to be using projection veiwing and if not then it sets it to use ortho projection 
        {
            projection = glm::perspective(glm::radians(fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 1000.0f);
        }
        else
        {
            float orthoSize = 10.0f;
            float aspectRaito = (float)SCR_WIDTH / (float)SCR_HEIGHT;
            projection = glm::ortho(-orthoSize * aspectRaito, orthoSize * aspectRaito, -orthoSize, orthoSize, 0.1f, 1000.0f);// makes the projection 
            //be ortho 
        }
       

        // camera/view transformation
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
       
        // activate shader
      //  ourShader.use();
        //ourShader.setMat4("view", view);
       // ourShader.setMat4("projection", projection);
        // set light uniforms
       // ourShader.setVec3("viewPos", camera.Position);
      //  ourShader.setVec3("lightPos", lightPos);
       // ourShader.setInt("blinn", blinn);
 

        //activate shader when setting uniforms/drawing objects 
        lightingShader.use(); //calls to use the lighting shader that was made from my shader class 
        lightingShader.setVec3("objectColor", 1.0f, 0.5f, 0.31f); //sets the object color with passing in a vec3 and calling set vec3 from my shader class
        lightingShader.setFloat("ambientK", ambientK); //sets a float using the ambientk value and my set float in my shader class
        lightingShader.setFloat("diffuseK", diffuseK); //sets a float using the diffusek value and my set float in my shader class
        lightingShader.setFloat("specularK", specularK); //sets a float using the speculark value and my set float in my shader class
        lightingShader.setFloat("shininess", shininess); //sets a float using the shininess value and my set float in my shader class
        lightingShader.setVec3ID("lightColor", lightColor); //sets the lightcolor to be the lightColor that is a vec 3 by using my shader class
        //setVec3ID so it can be a sigle vec3 passed in 
        lightingShader.setVec3ID("lightPos", lightPos);//sets the light postion to be the lightPos that is a vec 3 by using my shader class
        //setVec3ID so it can be a sigle vec3 passed in 
        lightingShader.setVec3ID("viewPos", cameraPos);//sets the view postion to be the cameraPos that is a vec 3 by using my shader class
        //setVec3ID so it can be a sigle vec3 passed in 
        lightingShader.setMat4("projection", projection); //it sets the projection to be the mat4 projection by using set mat4 in my shader class
        lightingShader.setMat4("view", view); //it sets the view to be the mat4 view by using set mat4 in my shader class
        lightingShader.setInt("blinn", blinn); // it sets the blinn to be the value of the blinn by using set int from my shadder class 
        lightingShader.setBool("useTexture", true); // it sets useTexture to be ture by using the set bool in my shadder class
        texture1.Bind(0); //binds the texture 
        lightingShader.setInt("texture1", 0); // it sets the texture1 to be the 0 by using set int from my shadder class 



       // texture1.Bind(0); //binds the textures to 0 
   
        // render boxes/cubes
      /*  glBindVertexArray(cubeVAO);
        for (unsigned int i = 0; i < 20; i++)
        {
            // calculate the model matrix for each object and pass it to shader before drawing
            glm::mat4 model = glm::mat4(1.0f); //initialize matrix to identity matrix first
            model = glm::translate(model, cubePositions[i]); //gest the cubes potion
            model = glm::scale(model, glm::vec3(cubeScales[i])); //gets the cubes size/scale
            float angle = 20.0f * i;
            model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            lightingShader.setMat4("model", model);
            glDrawArrays(GL_TRIANGLES, 0, 36); //draws the cubes
        }

        // also draw the lamp object
        lightCubeShader.use(); //uses my shadder class 
        lightCubeShader.setMat4("projection", projection); //it sets the projection to be the mat4 projection by using set mat4 in my shader class
        lightCubeShader.setMat4("view", view); //it sets the view to be the mat4 view by using set mat4 in my shader class
        lightCubeShader.setVec3ID("lightColor", lightColor); //sets the lightcolor to be the lightColor that is a vec 3 by using my shader class
        //setVec3ID so it can be a sigle vec3 passed in 
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, lightPos);
        model = glm::scale(model, glm::vec3(0.2f));
        lightCubeShader.setMat4("model", model); //sets the model to be the value of model uign set mat4 in my shadder class

        glBindVertexArray(lightCubeVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36); //draws the lightCube
        */
        glUniform1i(renderAsPointsLoc, renderAsPoints);

        // Draw plane
        lightingShader.use();
        lightingShader.setInt("shadingMode", shadingMode);
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, -1.0f, 0.0f));
        lightingShader.setMat4("model", model);
        if (renderAsPoints) {
            glPointSize(5.0f);
        }
        planeMesh->draw(renderAsPoints);

        // Draw sphere
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(2.0f, 0.0f, 0.0f));
        lightingShader.setMat4("model", model);
        if (renderAsPoints) {
            glPointSize(5.0f);
        }
        sphereMesh->draw(renderAsPoints);

        // Draw cylinder
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(-2.0f, 0.0f, 0.0f));
        lightingShader.setMat4("model", model);
        if (renderAsPoints) {
            glPointSize(5.0f);
        }
        cylinderMesh->draw(renderAsPoints);

        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, 1.5f, 0.0f));
        lightingShader.setMat4("model", model);
        if (renderAsPoints) {
            glPointSize(5.0f);
        }
        torusMesh->draw(renderAsPoints);


 

        lightCubeShader.use();
        lightCubeShader.setMat4("projection", projection);
        lightCubeShader.setMat4("view", view);
        lightCubeShader.setVec3ID("lightColor", lightColor);
        model = glm::mat4(1.0f);
        model = glm::translate(model, lightPos);
        lightCubeShader.setMat4("model", model);
        //lightSphereMesh.draw(false);



        //start drawing ImGUI
        ImGui_ImplGlfw_NewFrame();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();


        //create a window called settings 
        ImGui::Begin("Settings"); //adds the setting to the top/start
        ImGui::Text("Lighting Controls"); //adds the text light controls 
        ImGui::DragFloat3("Light Position", &lightPos.x, 0.1f); //adds a 3 drag float and sets it to be a referance to the lights postion
        //so that if they user drags them then it chaged the postion of the light 
        ImGui::ColorEdit3("Light Color", &lightColor.r); //adds a color edit 3 so and sets it to be a referance to the lightColors so that 
        //when the user changes the values the cubes/lights color changes too that color 
        ImGui::SliderFloat("Ambient K", &ambientK, 0.0f, 1.0f); //add a slider float and sets it to be a referance to the ambientK and it also clamps
        //it to 0 and 1 and it lets the user control the ambient values of the light 
        ImGui::SliderFloat("DiffuseK", &diffuseK, 0.0f, 1.0f);//add a slider float and sets it to be a referance to the diffuseK and it also clamps
        //it to 0 and 1 and it lets the user control the diffuse values of the light 
        ImGui::SliderFloat("SpecularK", &specularK, 0.0f, 1.0f);//add a slider float and sets it to be a referance to the specualrK and it also clamps
        //it to 0 and 1 and it lets the user control the specular values of the light 
        ImGui::SliderFloat("Shininess", &shininess, 2.0f, 1024.0f);//add a slider float and sets it to be a referance to the shininess and it also clamps
        //it to 2 and 1024 and it lets the user control the shininess values of the light 
        ImGui::Text("Press B to toggle on and off Blinn-Phong"); //it adds text that tells the user that if the press b it toggles blinn-phong
        ImGui::Text("Right click to move camera"); //adds text that tells the users to right click if they want to move their camera 
        ImGui::Separator();
        ImGui::Text("Shapes Contols");
       
        //keeping track of the values changing
        static int lastPlaneSubdivisions = planeSubdiv;
        static int lastSphereSegments = sphereSeg;
        static float lastSphereRadius = sphereRadius;
        static int lastCylinderSegments = cylinderSeg;
        static float lastCylinderHeight = cylinderHeight;
        static float lastCylinderRadius = cylinderRaduis;
        static float lastTorusMainRadius = torusMainRaduis;
        static float lastTorusRadius = torusRadius;
        static int lastTorusMainSegments = torusMainSeg;
        static int lastTorusSegments = torusSeg;

        
        ImGui::SliderInt("Plane subdivsions", &planeSubdiv, 1, 50);
        ImGui::SliderInt("Sphere Segments", &sphereSeg, 3, 64);
        ImGui::SliderFloat("Sphere radius", &sphereRadius, 0.1f, 2.0f);
        ImGui::SliderInt("cylinder segments", &cylinderSeg, 3, 64);
        ImGui::SliderFloat("cylinder height", &cylinderHeight, 0.1f, 3.0f);
        ImGui::SliderFloat("cylider radius", &cylinderRaduis, 0.1f, 1.0f);
        ImGui::SliderFloat("Torus Main Radius", &torusMainRaduis, 0.5f, 2.0f);
        ImGui::SliderFloat("Torus Radius", &torusRadius, 0.1f, 0.5f);
        ImGui::SliderInt("Torus Main Segement", &torusMainSeg, 3, 64);
        ImGui::SliderInt("Torus Segments", &torusSeg, 3, 32);

        if (ImGui::Checkbox("Wireframe Mode", &wireFrameMode))
        {
            if (wireFrameMode)
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            else
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }
        ImGui::Checkbox("Render As Points", &renderAsPoints);
        const char* shadingModes[] = { "UV Mode", "Normal Mode", "Shaded Mode" };
        ImGui::Combo("Shading Mode", &shadingMode, shadingModes, 3);

        
        if (planeSubdiv != lastPlaneSubdivisions) {
            delete planeMesh;
            planeMesh = createPlaneMeshPtr(planeSubdiv);
            lastPlaneSubdivisions = planeSubdiv;
        }

        if (sphereSeg != lastSphereSegments || sphereRadius != lastSphereRadius) {
            delete sphereMesh;
            sphereMesh = createSphereMeshPtr(sphereRadius, sphereSeg);
            lastSphereSegments = sphereSeg;
            lastSphereRadius = sphereRadius;
        }

        if (cylinderSeg != lastCylinderSegments || cylinderHeight != lastCylinderHeight || cylinderRaduis != lastCylinderRadius) {
            delete cylinderMesh;
            cylinderMesh = createCylinderMeshPtr(cylinderHeight, cylinderRaduis, cylinderSeg);
            lastCylinderSegments = cylinderSeg;
            lastCylinderHeight = cylinderHeight;
            lastCylinderRadius = cylinderRaduis;
        }

        if (torusMainRaduis != lastTorusMainRadius || torusRadius != lastTorusRadius || torusMainSeg != lastTorusMainSegments || torusSeg != lastTorusSegments) {
            delete torusMesh;
            torusMesh = createTorusMeshPtr(torusMainRaduis, torusRadius, torusMainSeg, torusSeg);
            lastTorusMainRadius = torusMainRaduis;
            lastTorusRadius = torusRadius;
            lastTorusMainSegments = torusMainSeg;
            lastTorusSegments = torusSeg;
        }
        
        ImGui::End(); //is the end of the menu 

        //actually render IMGUI elements using OpenGL
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());


        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
   // glDeleteVertexArrays(1, &VAO);
  //  glDeleteVertexArrays(1, &cubeVAO);
   // glDeleteVertexArrays(1, &lightCubeVAO);
   // glDeleteBuffers(1, &VBO);
    delete planeMesh;
    delete sphereMesh;
    delete cylinderMesh;
    delete torusMesh;

    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow* window)
{
    static bool pKeyWasPressed = false;

    //tests if the user pressed b and if they did and blinnkeypressed is false then it sets blinn to be the oposite value and 
    //sets blinnKeyPressed to be true 
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS && !blinnKeyPressed)
    {
        blinn = !blinn;
        blinnKeyPressed = true;
    }
    //it tests if the b key was relased and if it was then it sets blinnkeyPressed to be false
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_RELEASE)
    {
        blinnKeyPressed = false;

    }

    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS && !pKeyWasPressed) //tests if the user pressed p and also if the pKeyWasPressed is flase and if it is then it sets 
        //pKeyWasPressed to true and also sets pKeyWasPressed to be true 
    {
        isPerspective = !isPerspective;
        pKeyWasPressed = true;
    }
    else if (glfwGetKey(window, GLFW_KEY_P) == GLFW_RELEASE) //if the p key is relaased it sets the pKeyWasPressed to flase
    {
        pKeyWasPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float cameraSpeed = static_cast<float>(2.5 * deltaTime); //sets the speed of the camera 

    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) //test if the user pressed left shift and if they did then it sets the camera speed to be itself times 2 
        cameraSpeed *= 2.0f;

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) //test if the user pressed q and if they did then it sets camera postion to be the vlaue of camera postion subtract iteself and the 
        //value of cameraUP times camera spped to make it go down
        cameraPos -= cameraUp * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)//test if the user pressed e and if they did then it sets camera postion to be the vlaue of camera postion add iteself and the 
        //value of cameraUP times camera spped to make it go up 
        cameraPos += cameraUp * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)//test if the user pressed w and if they did then it sets cameraPos to be itself + cameraspeed times camerafront
        //to make the camera move forwad
        cameraPos += cameraSpeed * cameraFront;

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)//test if the user pressed s and if they did then it sets cameraPos to be itself - cameraspeed times camerafront
        //to make the camera move back
        cameraPos -= cameraSpeed * cameraFront;

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)//test if the user pressed a and if they did then it sets cameraPos to be itself - glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed
        //to make the camera move to the side
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)//test if the user pressed a and if they did then it sets cameraPos to be itself + glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed
        //to make the camera move to the side
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_2) == GLFW_PRESS) //test if the the right mouse of mosue button 2 is pressed and if that is true
        //then it goes throgh some logic and more test to see if it will lock or unlock the mouse 
    {
        if (!rightMousePressed) //if rightMousePressed is false then it sets first mouse and rightMousePressed to be true
        {
            firstMouse = true;
            rightMousePressed = true;
        }
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //Locks the mouse 
      
    }
    else //if rightMousePressed is not ture then it test if it is true 
    {
        if (rightMousePressed) //it test if rightMousePressed is true and if it is it sets it to false
        {
            rightMousePressed = false;
        }
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL); //Unlocks the mosue 
  
    }
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    //the gl viewport 
    // make sure the viewport matches the new window dimensions
    glViewport(0, 0, width, height);
}

// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (!rightMousePressed) //it test if rightMousePressed is not true and if that is right then it sets lastX to xpos, lastY to ypos and
        //then returns due to the mouse being used for the menu and not moving 
    {
        lastX = xpos;
        lastY = ypos;
        return;
    }

    if (firstMouse) //test if FirstMouse is ture and if it is then it sets lastX to xpos, lastY to ypos and sets firstMouse to be false
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f; // change this value to your liking
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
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

// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    fov -= (float)yoffset; //sets the fov to make a zoom with the mosuse 
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 120.0f)
        fov = 120.0f;
}













