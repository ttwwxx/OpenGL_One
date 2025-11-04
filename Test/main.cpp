#include <glad/glad.h>      
#include <GLFW/glfw3.h>    

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include"Shader.h"
#include"Material.h"
#include"Camera.h"
#include"Light.h"
#include"LightDirection.h"
#include"lightPoint.h"
#include"lightSpot.h"
#include"Mesh.h"
#include"Model.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

//窗口设置
const unsigned int SCR_WIDTH = 1024;
const unsigned int SCR_HEIGHT = 1024;

float lastX = 512;
float lastY = 512;
bool firstMouse = true;

Camera camera(glm::vec3(0.0f, 2.0f, -5.0f), glm::radians(0.0f), glm::radians(0.0f), glm::vec3(0, 1.0f, 0.0f));



void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }
    //z
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        camera.speedZ = 0.5f;

    }
    else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        camera.speedZ = -0.5f;
    }
    else {
        camera.speedZ = 0.0f;
    }
    //X
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        camera.speedX = -0.5f;

    }
    else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        camera.speedX = 0.5f;
    }
    else {
        camera.speedX = 0.0f;
    }
    //X
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        camera.speedY = -0.5f;

    }
    else if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    {
        camera.speedY = 0.5f;
    }
    else {
        camera.speedY = 0.0f;
    }
}

void mouse_callback(GLFWwindow* window, double xPos, double yPos)
{

    if (firstMouse == true)
    {
        lastX = xPos;
        lastY = yPos;
        firstMouse = false;
    }
    float deltaX, deltaY;
    deltaX = xPos - lastX;
    deltaY = yPos - lastY;

    lastX = xPos;
    lastY = yPos;

    camera.ProcessMouseMovement(deltaX, deltaY);
}
unsigned int LaodImageToGPU(const char* filename, GLint internalFormat, GLenum format, int textureSlot) {
    unsigned int TexBuffer;
    glGenTextures(1, &TexBuffer);
    glBindTexture(GL_TEXTURE_2D, TexBuffer);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannel;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(filename, &width, &height, &nrChannel, 0);

    if (data)
    {
        // Auto select format based on channels
        GLenum imageFormat = GL_RGB;
        if (nrChannel == 1)
            imageFormat = GL_RED;
        else if (nrChannel == 3)
            imageFormat = GL_RGB;
        else if (nrChannel == 4)
            imageFormat = GL_RGBA;

        // Use correct function
        glTexImage2D(GL_TEXTURE_2D, 0, imageFormat, width, height, 0, imageFormat, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        printf("load image failed.");

    }
    stbi_image_free(data);
    return TexBuffer;
}
int main(int argc, char* argv[])
{
    std::string exePath = argv[0];
    std::string modelDir = exePath.substr(0, exePath.find_last_of('\\'));
    std::string modelPath = modelDir + "\\model\\chair.obj";
    /*std::cout << exePath.substr(0, exePath.find_last_of('\\')) + "\\model\\chair.obj" << std::endl;*/
    //glfw初始化和配置
#pragma endregion
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //glfw创建窗口
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    //鼠标设置
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouse_callback);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Set viewport
    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);

    // Enable VSync to prevent screen tearing and flickering
    glfwSwapInterval(1);
    std::cout << "[Init] OpenGL initialized successfully, VSync enabled" << std::endl;
    std::cout << "[Init] Viewport set to " << SCR_WIDTH << "x" << SCR_HEIGHT << std::endl;
    //设置顶点数据：位置，颜色，UV
    float vertices[] = {
        // positions         // normals           // texture coords
       -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  0.0f,
        0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  0.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  1.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  1.0f,
       -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  1.0f,
       -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  0.0f,

       -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,
        0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  0.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  1.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  1.0f,
       -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  1.0f,
       -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,

       -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  0.0f,
       -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  1.0f,
       -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
       -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
       -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  0.0f,
       -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  0.0f,

        0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,
        0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  1.0f,
        0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
        0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
        0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  0.0f,
        0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,

       -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  1.0f,
        0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  1.0f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f,
       -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  0.0f,
       -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  1.0f,

       -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  1.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f,
       -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  0.0f,
       -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f
    };


    unsigned int indices[] = {
        0,1,2,
        2,3,0
    };

    glm::vec3 cubePositions[] = {
        glm::vec3(0.0f,  0.0f,  0.0f),
        glm::vec3(2.0f,  5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3(2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f,  3.0f, -7.5f),
        glm::vec3(1.3f, -2.0f, -2.5f),
        glm::vec3(1.5f,  2.0f, -2.5f),
        glm::vec3(1.5f,  0.2f, -1.5f),
        glm::vec3(-1.3f,  1.0f, -1.5f)
    };
    // positions of the point lights
    glm::vec3 pointLightPositions[] = {
        glm::vec3(0.0f,  0.2f,  0.0f),
        glm::vec3(2.3f, -3.3f, -4.0f),
        glm::vec3(-4.0f,  2.0f, -12.0f),
        glm::vec3(0.0f,  0.0f, -3.0f)
    };
    //开启z-buffer
    glEnable(GL_DEPTH_TEST);  // Re-enabled
    glDisable(GL_CULL_FACE);  // Keep face culling off
    std::cout << "[Init] Depth test ENABLED, face culling DISABLED" << std::endl;

#pragma region Shader Declare
    // Use real lighting shader
    Shader* myShader = new Shader("multiple_lightvs.vert", "multiple_lightfs.frag");
    std::cout << "[Shader] Using lighting shader with textures" << std::endl;
#pragma endregion
#pragma region Init Material
    //Shader* myShader,unsigned int myDiffuse, unsigned int mySpecular, float myShininess
    // Only load diffuse texture, use 0 for specular
    Material* myMaterial = new Material(myShader,
        LaodImageToGPU("diffuse.png", GL_RGB, GL_RGB, Shader::DIFFUSE),
        0,  // No specular texture
        32.0f);
#pragma endregion  
#pragma region Light Declare
    LightDirection lightdirectional(
        glm::vec3(0.5f, 0.5f, 0.5f),      // ambient - increased
        glm::vec3(1.0f, 1.0f, 1.0f),      // specular
        glm::vec3(-0.2f, -1.0f, -0.3f),   // direction (pointing down)
        glm::vec3(1.0f, 1.0f, 1.0f));     // diffuse - increased
#pragma endregion
#pragma region LightPoint Declare
    lightPoint lightpoint0(
        pointLightPositions[0],
        glm::vec3(0.05f, 0.05f, 0.05f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(0.5f, 0.5f, 0.5f)  // Moderate white light
    );
    lightPoint lightpoint1(
        pointLightPositions[1],
        glm::vec3(0.05f, 0.05f, 0.05f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(0.5f, 0.5f, 0.5f)  // Moderate white light
    );
    lightPoint lightpoint2(
        pointLightPositions[2],
        glm::vec3(0.05f, 0.05f, 0.05f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(0.5f, 0.5f, 0.5f)  // Moderate white light
    );
    lightPoint lightpoint3(
        pointLightPositions[3],
        glm::vec3(0.05f, 0.05f, 0.05f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(0.5f, 0.5f, 0.5f)  // Moderate white light
    );
#pragma endregion
    //glm::vec3 position, glm::vec3 angels, glm::vec3 diffuse, glm::vec3 ambient
#pragma region lightSpot Declare
    lightSpot lightspot(glm::vec3(camera.Position.x, camera.Position.y, camera.Position.z),
        glm::vec3(2.0f, 2.0f, 2.0f),
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 0.0f)
    );
#pragma endregion

    // 定义VAO.VBO
#pragma region Init and Load Models to VAO,VBO
    //Mesh cube(vertices);
    std::cout << "[Main] Starting model load..." << std::endl;
    std::cout << "[Main] Model path: " << exePath.substr(0, exePath.find_last_of('\\')) + "\\model\\chair.obj" << std::endl;
    Model model(exePath.substr(0, exePath.find_last_of('\\')) + "\\model\\chair.obj");
    std::cout << "[Main] Model loaded, mesh count: " << model.meshes.size() << std::endl;
    //unsigned int VBO;
    //unsigned int VAO;

    //glGenBuffers(1, &VBO);
    //glGenVertexArrays(1, &VAO);

    //glBindVertexArray(VAO);
    //glBindBuffer(GL_ARRAY_BUFFER, VBO);
    //
    //glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    //glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    //glEnableVertexAttribArray(0);
    //glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    //glEnableVertexAttribArray(1);
    //glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    //glEnableVertexAttribArray(2);

    //// 解绑
    //glBindBuffer(GL_ARRAY_BUFFER, 0);
    //glBindVertexArray(0);
    //计算变换矩阵
    glm::mat4 trans = glm::mat4(1.0f);
    glm::mat4 modelMat = glm::mat4(1.0f);  // 初始化为单位矩阵
    glm::mat4 viewMat = glm::mat4(1.0f);
    glm::mat4 projMat = glm::mat4(1.0f);

    // Place model in front of camera (camera at (0,2,-5) looking towards -Z)
    modelMat = glm::translate(modelMat, glm::vec3(0.0f, 2.0f, -8.0f));  // In front of camera
    modelMat = glm::scale(modelMat, glm::vec3(0.5f, 0.5f, 0.5f));  // Scale down
    projMat = glm::perspective(glm::radians(60.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
    std::cout << "[Test] Using PERSPECTIVE projection, model at (0, 2, -8)" << std::endl;

    // Ready to render
    std::cout << "[Init] Starting render loop..." << std::endl;

    while (!glfwWindowShouldClose(window))
    {
        Light myLight(myShader, glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(10.0f, 10.0f, -5.0f));

        viewMat = camera.GetViewMatrix();  // Re-enabled camera
        processInput(window);

        // Dark background
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        // 激活纹理单元并绑定纹理
       /* glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, myMaterial->diffuse);
        glActiveTexture(GL_TEXTURE0 + 1);
        glBindTexture(GL_TEXTURE_2D, myMaterial->specular);
        glBindVertexArray(VAO);*/
        // 使用shader
        myShader->use();
        // 绘制10个立方体
        for (int i = 0; i < 1; i++)
        {
            // 使用外层定义的modelMat作为基础变换
            glm::mat4 finalModelMat = modelMat;

            // Set MVP matrices
            myShader->setMat4("modelMat", finalModelMat);
            myShader->setMat4("viewMat", viewMat);
            myShader->setMat4("projMat", projMat);

            // Set lighting uniforms
            myShader->setVec3("ambientColor", glm::vec3(0.6f, 0.6f, 0.6f));  // Increased ambient
            myShader->setInt("material.diffuse", Shader::DIFFUSE);
            myShader->setInt("material.specular", Shader::SPECULAR);
            myShader->setFloat("material.shininess", myMaterial->shininess);

            // Directional light
            myShader->setVec3("lightd.direction", lightdirectional.Direction);
            myShader->setVec3("lightd.ambient", lightdirectional.Ambient);
            myShader->setVec3("lightd.diffuse", lightdirectional.Diffuse);
            myShader->setVec3("lightd.specular", lightdirectional.Specular);

            // Point lights
            myShader->setVec3("lightps[0].position", lightpoint0.position);
            myShader->setVec3("lightps[0].ambient", lightpoint0.ambient);
            myShader->setVec3("lightps[0].diffuse", lightpoint0.diffuse);
            myShader->setVec3("lightps[0].specular", lightpoint0.specular);
            myShader->setFloat("lightps[0].constant", lightpoint0.constant);
            myShader->setFloat("lightps[0].linear", lightpoint0.linear);
            myShader->setFloat("lightps[0].quadratic", lightpoint0.quaratic);

            myShader->setVec3("lightps[1].position", lightpoint1.position);
            myShader->setVec3("lightps[1].ambient", lightpoint1.ambient);
            myShader->setVec3("lightps[1].diffuse", lightpoint1.diffuse);
            myShader->setVec3("lightps[1].specular", lightpoint1.specular);
            myShader->setFloat("lightps[1].constant", lightpoint1.constant);
            myShader->setFloat("lightps[1].linear", lightpoint1.linear);
            myShader->setFloat("lightps[1].quadratic", lightpoint1.quaratic);

            myShader->setVec3("lightps[2].position", lightpoint2.position);
            myShader->setVec3("lightps[2].ambient", lightpoint2.ambient);
            myShader->setVec3("lightps[2].diffuse", lightpoint2.diffuse);
            myShader->setVec3("lightps[2].specular", lightpoint2.specular);
            myShader->setFloat("lightps[2].constant", lightpoint2.constant);
            myShader->setFloat("lightps[2].linear", lightpoint2.linear);
            myShader->setFloat("lightps[2].quadratic", lightpoint2.quaratic);

            myShader->setVec3("lightps[3].position", lightpoint3.position);
            myShader->setVec3("lightps[3].ambient", lightpoint3.ambient);
            myShader->setVec3("lightps[3].diffuse", lightpoint3.diffuse);
            myShader->setVec3("lightps[3].specular", lightpoint3.specular);
            myShader->setFloat("lightps[3].constant", lightpoint3.constant);
            myShader->setFloat("lightps[3].linear", lightpoint3.linear);
            myShader->setFloat("lightps[3].quadratic", lightpoint3.quaratic);

            // Spotlight
            myShader->setVec3("lights.position", lightspot.Position);
            myShader->setVec3("lights.ambient", lightspot.Ambient);
            myShader->setVec3("lights.diffuse", lightspot.Diffuse);
            myShader->setVec3("lights.angles", lightspot.Angles);
            myShader->setFloat("lights.cosInnerphy", lightspot.cosInnerphy);
            myShader->setFloat("lights.cosOutphy", lightspot.cosOutphy);

            myShader->setVec3("cameraPos", camera.Position);
            //glDrawArrays(GL_TRIANGLES, 0, 36);
            //cube.Draw(myMaterial->shader);
            // 绘制模型 - MUST use myShader directly!
            model.Draw(myShader, finalModelMat);

            // 检查OpenGL错误
            GLenum err;
            while ((err = glGetError()) != GL_NO_ERROR) {
                std::cout << "[OpenGL Error] Code: " << err << std::endl;
            }

        }

        /*  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);*/

        glfwSwapBuffers(window);
        glfwPollEvents();
        camera.UpdateCameraPosition();


    }

    /* glDeleteVertexArrays(1, &VAO);
     glDeleteBuffers(1, &VBO);*/


    glfwTerminate();
    return 0;
}


void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}