#pragma once

#include <vulkan/vulkan.h>
#include <VkBootstrap.h>
#include <iostream>
#include "../../Window/Window.h"

class Context
{
public:
    bool InitSurface(GLFWwindow *window);
    bool InitInstance();
    bool InitPhysdeviceSelector();
    bool InitDevice();
    bool InitGraphVkQueue();
    bool InitGraphQueueFamilyIndex();
    bool InitVulkan();
    bool ClearVulkanCtx();
    VkInstance GetInstance() const { return instance; }
    VkDevice GetDevice() const { return device; }
    VkPhysicalDevice GetPhysicalDevice() const { return phys_device; }
    const vkb::Device &GetVkbDevice() const { return vkb_device; }
    VkQueue GetGraphicsQueue() const { return graphics_queue; }
    VkQueue GetPresentQueue() const { return present_queue; }
    uint32_t GetGraphicsQueueFamilyIndex() const { return graphics_queue_family_index; }

    const WindowKhr &GetWindow() const { return win; }
    WindowKhr &GetWindow() { return win; }

private:
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    vkb::Instance vkb_inst{};
    VkInstance instance = VK_NULL_HANDLE;
    vkb::PhysicalDevice phys_device{};
    VkDevice device = VK_NULL_HANDLE;
    vkb::Device vkb_device{};
    VkQueue graphics_queue = VK_NULL_HANDLE;
    VkQueue present_queue = VK_NULL_HANDLE;
    uint32_t graphics_queue_family_index = 0;
    WindowKhr win{};
};
