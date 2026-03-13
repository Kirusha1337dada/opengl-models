#include "Object.h"

Object::Object() : VAO(0), VBO(0), position(0.0f), color(1.0f), shininess(32.0f) {}

Object::Object(float* vertices, size_t size, const glm::vec3& pos, const glm::vec3& col, float shin = 32.0f)
{
    Object::init(vertices, size, pos, col, shin);
}

inline void Object::init(float* vertices, size_t size, const glm::vec3& pos, const glm::vec3& col, float shin = 32.0f)
{
    position = pos;
    color = col;
    shininess = shin;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

void Object::draw(const GLuint& shaderID, const glm::mat4& view, const glm::mat4& proj)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);

    glUniformMatrix4fv(glGetUniformLocation(shaderID, "model"), 1, GL_FALSE, &model[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(shaderID, "view"), 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(shaderID, "projection"), 1, GL_FALSE, &proj[0][0]);
    glUniform3fv(glGetUniformLocation(shaderID, "baseColor"), 1, &color[0]);
    glUniform1f(glGetUniformLocation(shaderID, "shininess"), shininess);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void Object::drawWithModel(const GLuint& shaderID, const glm::mat4& model, const glm::mat4& view, const glm::mat4& proj)
{
    glUniformMatrix4fv(glGetUniformLocation(shaderID, "model"), 1, GL_FALSE, &model[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(shaderID, "view"), 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(shaderID, "projection"), 1, GL_FALSE, &proj[0][0]);
    glUniform3fv(glGetUniformLocation(shaderID, "baseColor"), 1, &color[0]);
    glUniform1f(glGetUniformLocation(shaderID, "shininess"), shininess);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void Object::drawObj(const GLuint& shaderID, const glm::mat4& model, const glm::mat4& view, const glm::mat4& proj)
{
    glUniformMatrix4fv(glGetUniformLocation(shaderID, "model"), 1, GL_FALSE, &model[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(shaderID, "view"), 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(shaderID, "projection"), 1, GL_FALSE, &proj[0][0]);
    glUniform1f(glGetUniformLocation(shaderID, "shininess"), shininess);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}

Object::Object(const std::vector<float>& vertices, const glm::vec3& pos, float shin)
{
    initObj(vertices, pos, shin);
}

void Object::initObj(const std::vector<float>& vertices, const glm::vec3& pos, float shin)
{
    position = pos;
    shininess = shin;
    vertexCount = vertices.size() / 8;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);
}