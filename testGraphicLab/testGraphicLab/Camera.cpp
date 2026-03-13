#include "Camera.h"

Camera::Camera(const glm::vec3& startPos = glm::vec3(0.0f, 1.5f, 5.0f)) : 
pos(startPos), front(0.0f, 0.0f, -1.0f), 
up(0.0f, 1.0f, 0.0f),
yaw(-90.0f), pitch(0.0f) {}

glm::mat4 Camera::getViewMatrix() const { return glm::lookAt(pos, pos + front, up); }

glm::vec3 Camera::getPosition() const { return pos; }

void Camera::processKeyboard(GLFWwindow* window, float speed)
{
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) pos += speed * front;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) pos -= speed * front;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) pos -= glm::normalize(glm::cross(front, up)) * speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) pos += glm::normalize(glm::cross(front, up)) * speed;
}

void Camera::processMouse(float xoffset, float yoffset)
{
    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(direction);
}