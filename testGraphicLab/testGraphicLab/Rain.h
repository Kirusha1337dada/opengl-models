#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>


struct Drop
{
    glm::vec3 pos;
    float speed;
};

class Rain
{
private:
    GLuint VAO, VBO;
    std::vector<Drop> drops;
    int count;
public:
    Rain(int count);
    void update(float dt);
    void draw(const GLuint& shaderId, const glm::mat4& view, const glm::mat4& proj) const;
    void initBuffers();
    void respawn(Drop& d) const;

};

