
#include <Window.h>
#include "../VulkanCTX/CtxBase/ctx.h"
bool WindowKhr::InitWindow()
{
    Context ctx;
    WindowKhr winKHR;
    if (!glfwInit())
    {
        return false;
    }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    window = glfwCreateWindow(1920, 1080, "Pannocorf", nullptr, nullptr);
    VkResult glfw_result = glfwCreateWindowSurface(ctx.GetInstance(), window, nullptr, &winKHR.surface);
    if (glfw_result != VK_SUCCESS)
    {
        std::cerr << "Failed to create window surface. Error: " << glfw_result << '\n';
        return false;
    }
    return true;
}
