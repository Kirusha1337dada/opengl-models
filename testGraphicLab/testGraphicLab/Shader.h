#pragma once

#include <GL/glew.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

class Shader
{
private:
    GLuint ID;
public:
    void checkCompile(const GLuint& shader, const std::string& type) const;
    void checkLink(const GLuint& program) const;
    Shader(const char* vertexPath, const char* fragmentPath);
    void use() const;
    void setMatrix4by4(const std::string& name, const float* value) const;
    GLuint getId() const;
};

