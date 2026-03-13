#pragma once

#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"

std::vector<float> load_model_file(const char* filename, glm::mat4 preTransform)
{
    std::vector<float> vertices;

    tinyobj::attrib_t attributes;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warning, error;

    if (!tinyobj::LoadObj(&attributes, &shapes, &materials, &warning, &error, filename))
    {
        std::cout << warning << error << '\n';
    }

    for (const auto& shape : shapes)
    {
        for (const auto& index : shape.mesh.indices)
        {
            glm::vec4 pos = {
                attributes.vertices[3 * index.vertex_index],
                attributes.vertices[3 * index.vertex_index + 1],
                attributes.vertices[3 * index.vertex_index + 2], 1
            };

            pos = preTransform * pos;

            glm::vec3 normal = {
                    attributes.normals[3 * index.normal_index],
                    attributes.normals[3 * index.normal_index + 1],
                    attributes.normals[3 * index.normal_index + 2]
            };
                
            normal = glm::normalize(glm::mat3(preTransform) * normal);

            vertices.push_back(pos.x);
            vertices.push_back(pos.y);
            vertices.push_back(pos.z);
            vertices.push_back(normal.x);
            vertices.push_back(normal.y);
            vertices.push_back(normal.z);

            if (index.texcoord_index >= 0) 
            {
                vertices.push_back(attributes.texcoords[2 * index.texcoord_index]);
                vertices.push_back(attributes.texcoords[2 * index.texcoord_index + 1]);
            }
            else 
            {
                vertices.push_back(0.0f);
                vertices.push_back(0.0f);
            }
        }
    }

    return vertices;
}