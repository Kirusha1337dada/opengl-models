#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <GL/glew.h>
#include "FastNoiseLite.h"

class LandscapeGeneration
{
private:
    GLuint VAO, VBO, EBO;
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    int width, depth;
    float scale;
public:
    LandscapeGeneration(int width, int depth, float scale);
    void drawLandscape(const GLuint& shaderId, const glm::mat4& model, const glm::mat4& view, const glm::mat4& proj);
    void generateLandscape();
    void setupMesh();
};

