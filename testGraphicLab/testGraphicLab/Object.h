#pragma once
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

class Object
{
private:
    GLuint VAO, VBO;
    glm::vec3 position;
    glm::vec3 color;
    float shininess;
    size_t vertexCount;
public:
    Object();
    Object(float* vertices, size_t size, const glm::vec3& pos, const glm::vec3& col, float shin);
    Object(const std::vector<float>& vertices, const glm::vec3& pos, float shin);
    void initObj(const std::vector<float>& vertices, const glm::vec3& pos, float shin);
    void init(float* vertices, size_t size, const glm::vec3& pos, const glm::vec3& col, float shin);
    void draw(const GLuint& shaderID, const glm::mat4& view, const glm::mat4& proj);
    void drawWithModel(const GLuint& shaderID, const glm::mat4& model, const glm::mat4& view, const glm::mat4& proj);
    void drawObj(const GLuint& shaderID, const glm::mat4& model, const glm::mat4& view, const glm::mat4& proj);
};