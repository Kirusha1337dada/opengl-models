#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>

class Camera
{
private:
    glm::vec3 pos;
    glm::vec3 front;
    glm::vec3 up;
    float yaw, pitch;
public:
    Camera(const glm::vec3& startPos);
    glm::mat4 getViewMatrix() const;
    glm::vec3 getPosition() const;
    void processKeyboard(GLFWwindow* window, float speed);
    void processMouse(float xoffset, float yoffset);
};

