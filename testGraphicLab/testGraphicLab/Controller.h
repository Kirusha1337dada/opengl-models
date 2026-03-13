#pragma once

#include <GLFW/glfw3.h>
#include "Camera.h"

inline void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    static float lastX = 960, lastY = 540;
    static bool firstMouse = true;
    if (firstMouse) 
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    Camera* camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));
    camera->processMouse(xoffset, yoffset);
}