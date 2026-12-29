#pragma once
#ifndef GLFW_INCLUDE_VULKAN
#define GLFW_INCLUDE_VULKAN
#endif
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>
#include <VkBootstrap.h>
#include <iostream>
class WindowKhr
{
public:
    bool InitWindow();
    GLFWwindow *window;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
};
