#pragma once
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <string>


class Skybox
{
private:
    GLuint VAO, VBO, texture;
public:
    Skybox(const std::vector<std::string>& faces);
    void drawSkybox(const GLuint& shaderId, const glm::mat4& view, const glm::mat4& proj);
};

