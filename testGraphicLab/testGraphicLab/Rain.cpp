#include "Rain.h"
#include <glm/gtc/type_ptr.hpp>

Rain::Rain(int count) : count(count)
{
    drops.resize(count);

    for (auto& d : drops)
        respawn(d);

    initBuffers();
}

void Rain::respawn(Drop& d) const
{
    d.pos = glm::vec3(
        (rand() % 200 - 100) / 5.0f, 
        (rand() % 100) / 2.0f + 5.0f,  
        (rand() % 200 - 100) / 5.0f  
    );

    d.speed = 20.0f + (rand() % 100) / 5.0f; 
}

void Rain::initBuffers()
{
    float rainVertices[] = {
        0.0f,  0.0f, 0.0f,   
        0.0f, -0.25f, 0.0f  
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(rainVertices), rainVertices, GL_STATIC_DRAW);

    
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);
}

void Rain::update(float dt)
{
    for (auto& d : drops)
    {
        d.pos.y -= d.speed * dt;

        if (d.pos.y < -1.0f)
            respawn(d);
    }
}

void Rain::draw(const GLuint& shaderId, const glm::mat4& view, const glm::mat4& proj) const
{
    glUseProgram(shaderId);

    glBindVertexArray(VAO);

    for (auto& d : drops)
    {
        glm::mat4 model(1.0f);
        model = glm::translate(model, d.pos);

        glUniformMatrix4fv(glGetUniformLocation(shaderId, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(shaderId, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shaderId, "projection"), 1, GL_FALSE, glm::value_ptr(proj));

        glDrawArrays(GL_LINES, 0, 2);
    }

    glBindVertexArray(0);
}