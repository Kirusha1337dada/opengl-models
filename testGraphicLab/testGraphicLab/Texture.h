#pragma once

#include <GL/glew.h>
#include <string>

class Texture
{
private:
    GLuint ID;
    int width, height, channels;
public:
    Texture(const std::string& filename);
    void bind(int unit) const;
    GLuint getId() const;
};

