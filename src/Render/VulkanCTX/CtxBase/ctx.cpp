#include "ctx.h"
#include <GLFW/glfw3.h>
#include <iostream>
#define VK_USE_PLATFORM_WIN32_KHR
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <vulkan/vulkan_win32.h>
Context ctx;
bool Context::InitSurface(GLFWwindow *window)
{
    if (!window || instance == VK_NULL_HANDLE)
        return false;

    auto createWin32Surface = reinterpret_cast<PFN_vkCreateWin32SurfaceKHR>(
        vkGetInstanceProcAddr(instance, "vkCreateWin32SurfaceKHR"));
    if (!createWin32Surface)
    {
        std::cerr << "vkCreateWin32SurfaceKHR not found (missing VK_KHR_win32_surface)\n";
        return false;
    }

    VkWin32SurfaceCreateInfoKHR info{};
    info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
    info.hinstance = GetModuleHandleA(nullptr);
    info.hwnd = glfwGetWin32Window(window);

    VkResult res = createWin32Surface(instance, &info, nullptr, &surface);
    if (res != VK_SUCCESS)
    {
        std::cerr << "vkCreateWin32SurfaceKHR failed: " << res << '\n';
        return false;
    }

    win.surface = surface;
    return true;
}

bool Context::InitInstance()
{
    uint32_t extCount = 0;
    const char **glfwExts = glfwGetRequiredInstanceExtensions(&extCount);

    vkb::InstanceBuilder builder;
    builder.set_app_name("Pannocorf")
        .request_validation_layers()
        .use_default_debug_messenger();

    if (glfwExts && extCount > 0)
        builder.enable_extensions(extCount, glfwExts);

    auto inst_ret = builder.build();
    if (!inst_ret)
    {
        std::cerr << "Failed to create Vulkan instance. Error: " << inst_ret.error().message() << '\n';
        return false;
    }

    vkb_inst = inst_ret.value();
    instance = vkb_inst.instance;
    return true;
}

bool Context::InitPhysdeviceSelector()
{
    vkb::PhysicalDeviceSelector selector{vkb_inst};
    if (surface != VK_NULL_HANDLE)
        selector.set_surface(surface);

    auto phys_ret = selector.select();
    if (!phys_ret)
    {
        std::cerr << "Failed to select Vulkan Physical Device. Error: " << phys_ret.error().message() << '\n';
        return false;
    }

    phys_device = phys_ret.value();
    return true;
}

bool Context::InitDevice()
{
    vkb::DeviceBuilder builder{phys_device};
    auto dev_ret = builder.build();
    if (!dev_ret)
    {
        std::cerr << "Failed to create Vulkan device. Error: " << dev_ret.error().message() << '\n';
        return false;
    }

    vkb_device = dev_ret.value();
    device = vkb_device.device;
    return true;
}

bool Context::InitGraphVkQueue()
{
    auto graphics_queue_ret = vkb_device.get_queue(vkb::QueueType::graphics);
    if (!graphics_queue_ret)
    {
        std::cerr << "Failed to get graphics queue. Error: " << graphics_queue_ret.error().message() << '\n';
        return false;
    }

    graphics_queue = graphics_queue_ret.value();
    return true;
}

bool Context::InitGraphQueueFamilyIndex()
{
    auto present_queue_ret = vkb_device.get_queue(vkb::QueueType::present);
    present_queue = present_queue_ret ? present_queue_ret.value() : graphics_queue;

    auto queue_family_index_ret = vkb_device.get_queue_index(vkb::QueueType::graphics);
    if (!queue_family_index_ret)
    {
        std::cerr << "Failed to get graphics queue index. Error: " << queue_family_index_ret.error().message() << '\n';
        return false;
    }

    graphics_queue_family_index = queue_family_index_ret.value();
    return true;
}

bool Context::InitVulkan()
{
    if (!InitInstance())
        return false;
    if (!InitPhysdeviceSelector())
        return false;
    if (!InitDevice())
        return false;
    if (!InitGraphVkQueue())
        return false;
    if (!InitGraphQueueFamilyIndex())
        return false;
    return true;
}

bool Context::ClearVulkanCtx()
{
    if (device != VK_NULL_HANDLE)
        vkDeviceWaitIdle(device);

    if (vkb_device.device != VK_NULL_HANDLE)
    {
        vkb::destroy_device(vkb_device);
        vkb_device = {};
        device = VK_NULL_HANDLE;
    }

    if (surface != VK_NULL_HANDLE && instance != VK_NULL_HANDLE)
    {
        vkDestroySurfaceKHR(instance, surface, nullptr);
        surface = VK_NULL_HANDLE;
        win.surface = VK_NULL_HANDLE;
    }

    if (vkb_inst.instance != VK_NULL_HANDLE)
    {
        vkb::destroy_instance(vkb_inst);
        vkb_inst = {};
        instance = VK_NULL_HANDLE;
    }

    return true;
}
