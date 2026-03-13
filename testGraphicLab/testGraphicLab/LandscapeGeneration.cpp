#include "LandscapeGeneration.h"


LandscapeGeneration::LandscapeGeneration(
    int width = 100, int depth = 100, float scale = 1.0f) : 
    width(width), depth(depth), scale(scale) 
    {
    generateLandscape();
    setupMesh();
    }

void LandscapeGeneration::generateLandscape()
{
    FastNoiseLite fnl;
    fnl.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    fnl.SetFrequency(0.03f);

    vertices.clear();
    indices.clear();

    for (int z(0); z <= depth; ++z)
    {
        for (int x(0); x <= width; ++x)
        {
            float nx = static_cast<float>(x) / width * 2.0f - 1.0f;
            float nz = static_cast<float>(z) / depth * 2.0f - 1.0f;

            float height = fnl.GetNoise(static_cast<float>(x), static_cast<float>(z));
            float river = 1.0f - abs(nz * 2.0f);

            height *= pow(river, 2.0f);

            float y = height * 4.0f;

            vertices.push_back(x * scale);
            vertices.push_back(y);
            vertices.push_back(z * scale);

            vertices.push_back(0.0f);
            vertices.push_back(1.0f);
            vertices.push_back(0.0f);
        }
    }

    for (int z(0); z < depth; ++z)
    {
        for (int x(0); x < width; ++x)
        {
            int topLeft = z * (width + 1) + x;
            int bottomLeft = (z + 1) * (width + 1) + x;

            indices.push_back(topLeft);
            indices.push_back(bottomLeft);
            indices.push_back(topLeft + 1);

            indices.push_back(topLeft + 1);
            indices.push_back(bottomLeft);
            indices.push_back(bottomLeft + 1);
        }
    }

    std::vector<glm::vec3> normalCounts((width + 1) * (depth + 1), glm::vec3(0.0f));

    for (size_t i(0); i < indices.size(); i += 3)
    {
        unsigned int i1 = indices[i];
        unsigned int i2 = indices[i + 1];
        unsigned int i3 = indices[i + 2];

        glm::vec3 v1(vertices[i1 * 6 + 0], vertices[i1 * 6 + 1], vertices[i1 * 6 + 2]);
        glm::vec3 v2(vertices[i2 * 6 + 0], vertices[i2 * 6 + 1], vertices[i2 * 6 + 2]);
        glm::vec3 v3(vertices[i3 * 6 + 0], vertices[i3 * 6 + 1], vertices[i3 * 6 + 2]);

        glm::vec3 normal = glm::normalize(glm::cross(v2 - v1, v3 - v1));

        normalCounts[i1] += normal;
        normalCounts[i2] += normal;
        normalCounts[i3] += normal;
    }

    for (int i(0); i < (width + 1) * (depth + 1); ++i) 
    {
        glm::vec3 n = glm::normalize(normalCounts[i]);
        vertices[i * 6 + 3] = n.x;
        vertices[i * 6 + 4] = n.y;
        vertices[i * 6 + 5] = n.z;
    }
}

void LandscapeGeneration::setupMesh()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void LandscapeGeneration::drawLandscape(const GLuint& shaderId, const glm::mat4& model, const glm::mat4& view, const glm::mat4& proj)
{
    glUniformMatrix4fv(glGetUniformLocation(shaderId, "model"), 1, GL_FALSE, &model[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(shaderId, "view"), 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(shaderId, "projection"), 1, GL_FALSE, &proj[0][0]);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);
}