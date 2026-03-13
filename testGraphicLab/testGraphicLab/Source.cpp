#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Camera.h"
#include "Shader.h"
#include "Object.h"
#include "Controller.h"
#include "Vertices.h"
#include "Object_Loader.h"
#include "Texture.h"
#include "LandscapeGeneration.h"
#include "Skybox.h"
#include "Rain.h"

int main()
{
    GLFWwindow* window;

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    window = glfwCreateWindow(1920, 1080, "my Scene", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glewInit();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Camera camera(glm::vec3(0.0f, 1.5f, 5.0f));
   
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetWindowUserPointer(window, &camera);
    glfwSetCursorPosCallback(window, mouse_callback);


    Shader shader(R"(C:\programs\testGraphicLab\testGraphicLab\vertex.glsl)", R"(C:\programs\testGraphicLab\testGraphicLab\fragment.glsl)");
    Shader skyboxShader(R"(C:\programs\testGraphicLab\testGraphicLab\skyboxVertex.glsl)", R"(C:\programs\testGraphicLab\testGraphicLab\skyboxFragment.glsl)");
    Shader rainShader(R"(C:\programs\testGraphicLab\testGraphicLab\rainVertex.glsl)", R"(C:\programs\testGraphicLab\testGraphicLab\rainFragment.glsl)");

    std::vector<float> chairObject = load_model_file(R"(C:\programs\testGraphicLab\testGraphicLab\models\Rocking_Chair.obj)", glm::scale(glm::mat4(1.0f), glm::vec3(0.5f)));
    std::vector<float> kettleObject = load_model_file(R"(C:\programs\testGraphicLab\testGraphicLab\models\kettleNew.obj)", glm::scale(glm::mat4(1.0f), glm::vec3(0.5f)));
    std::vector<float> cupObject = load_model_file(R"(C:\programs\testGraphicLab\testGraphicLab\models\cup.obj)", glm::scale(glm::mat4(1.0f), glm::vec3(0.5f)));
    std::vector<float> tableObject = load_model_file(R"(C:\programs\testGraphicLab\testGraphicLab\models\Table\table.obj)", glm::scale(glm::mat4(1.0f), glm::vec3(0.5f)));


    Texture chairTexture(R"(C:\programs\testGraphicLab\testGraphicLab\models\Textures\chair_basecolor.png)");
    Texture tableTexture(R"(C:\programs\testGraphicLab\testGraphicLab\models\Table\images.jpg)");
    Texture cupTexture(R"(C:\programs\testGraphicLab\testGraphicLab\models\MultiTextures\cupTexture.jpg)");

    Object ground(groundVertices, sizeof(groundVertices), glm::vec3(0.0f), glm::vec3(0.12f, 0.12f, 0.14f), 8.0f);
    Object chair(chairObject, glm::vec3(0.0f, 0.0f, -3.0f), 32.0f);
    Object kettle(kettleObject, glm::vec3(0.0f, 0.0f, -3.0f), 64.0f); //shin 32
    Object table(tableObject, glm::vec3(0.0f, 0.0f, -3.0f), 64.0f);
    Object cup(cupObject, glm::vec3(0.0f, 0.0f, -3.0f), 64.0f);
   

    std::vector<std::string> faces = {
         R"(C:\programs\testGraphicLab\testGraphicLab\models\SkyBox\px.png)", 
         R"(C:\programs\testGraphicLab\testGraphicLab\models\SkyBox\nx.png)",
         R"(C:\programs\testGraphicLab\testGraphicLab\models\SkyBox\py.png)", 
         R"(C:\programs\testGraphicLab\testGraphicLab\models\SkyBox\ny.png)",
         R"(C:\programs\testGraphicLab\testGraphicLab\models\SkyBox\pz.png)", 
         R"(C:\programs\testGraphicLab\testGraphicLab\models\SkyBox\nz.png)"
    };


    Rain rain(1500);
    Skybox skybox(faces);

    while (!glfwWindowShouldClose(window))
    {
        float dt = 0.016f;
        rain.update(dt);

        camera.processKeyboard(window, 0.05f);
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);

        glClearColor(0.5f, 0.7f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        glm::mat4 view = camera.getViewMatrix();
        glm::mat4 proj = glm::perspective(glm::radians(50.0f), 1920.f / 1080.f, 0.1f, 100.f);

        glm::vec3 lightDir = glm::normalize(glm::vec3(-0.3f, -1.0f, -0.2f));
        glm::vec3 lightColor(1.0f, 1.0f, 1.0f);
        glm::vec3 ambientColor(0.5f, 0.5f, 0.5f); //0.2 0.2 0.2

        glUniform3fv(glGetUniformLocation(shader.getId(), "lightDir"), 1, &lightDir[0]);
        glUniform3fv(glGetUniformLocation(shader.getId(), "lightColor"), 1, &lightColor[0]);
        glUniform3fv(glGetUniformLocation(shader.getId(), "ambientColor"), 1, &ambientColor[0]);
        glUniform3fv(glGetUniformLocation(shader.getId(), "viewPos"), 1, &camera.getPosition()[0]);
        glUniform1i(glGetUniformLocation(shader.getId(), "useTexture"), 0);

        
        ground.draw(shader.getId(), view, proj);


        glm::mat4 modelChair(1.0f);
        modelChair = glm::translate(modelChair, glm::vec3(-3.0f, 0.0f, 1.5f));
        modelChair = glm::rotate(modelChair, glm::radians(15.0f), glm::vec3(0, 1, 0));
        modelChair = glm::scale(modelChair, glm::vec3(0.12f));
        glUniform1i(glGetUniformLocation(shader.getId(), "useTexture"), 1);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, chairTexture.getId());
        glUniform1i(glGetUniformLocation(shader.getId(), "diffuseTex"), 0);
        chairTexture.bind(GL_TEXTURE0);
        chair.drawObj(shader.getId(), modelChair, view, proj);
        
        glUniform1i(glGetUniformLocation(shader.getId(), "useTexture"), 1);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, tableTexture.getId());
        glUniform1i(glGetUniformLocation(shader.getId(), "diffuseTex"), 0);
        glm::mat4 modelTable(1.0f);
        modelTable = glm::translate(modelTable, glm::vec3(0.0f, 0.0f, 2.5f));
        modelTable = glm::rotate(modelTable, glm::radians(90.0f), glm::vec3(0, 1, 0));
        modelTable = glm::scale(modelTable, glm::vec3(3.0f));  
        table.drawObj(shader.getId(), modelTable, view, proj);

        glUniform1i(glGetUniformLocation(shader.getId(), "useTexture"), 1);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, tableTexture.getId());
        glUniform1i(glGetUniformLocation(shader.getId(), "diffuseTex"), 0);
        glm::mat4 modelCup(1.0f);
        modelCup = glm::translate(modelCup, glm::vec3(-0.6f, 0.9f, 2.4f));
        modelCup = glm::scale(modelCup, glm::vec3(8.0f));
        glBindTexture(GL_TEXTURE_2D, cupTexture.getId());
        cup.drawObj(shader.getId(), modelCup, view, proj);

        glUniform1i(glGetUniformLocation(shader.getId(), "useTexture"), 0);
        glm::mat4 modelKettle(1.0f);
        glm::vec3 kettleColor(1.0f, 0.0f, 0.0f);
        modelKettle = glm::translate(modelKettle, glm::vec3(0.9f, 0.9f, 2.7f));
        modelKettle = glm::scale(modelKettle, glm::vec3(10.0f));
        glUniform1i(glGetUniformLocation(shader.getId(), "useFlatShading"), 0);
        glUniform1i(glGetUniformLocation(shader.getId(), "useToonShading"), 1);
        glUniform3fv(glGetUniformLocation(shader.getId(), "baseColor"), 1, &kettleColor[0]);
        kettle.drawObj(shader.getId(), modelKettle, view, proj);
        glUniform1i(glGetUniformLocation(shader.getId(), "useToonShading"), 0);

        rainShader.use();
        rain.draw(rainShader.getId(), view, proj);

        skyboxShader.use();
        skybox.drawSkybox(skyboxShader.getId(), view, proj);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
