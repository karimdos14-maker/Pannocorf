bool WindowKhr::InitWindow()
{
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    GLFWwindow *window = glfwCreateWindow(1920, 1080, "Pannocorf", nullptr, nullptr);

    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkResult glfw_result = glfwCreateWindowSurface(vkb_inst, window, nullptr, &surface);
    if (glfw_result != VK_SUCCESS)
    {
        std::cerr << "Failed to create window surface. Error: " << glfw_result << '\n';
        return false;
    }
    if (!glfwInit())
    {
        return false;
    }
}
