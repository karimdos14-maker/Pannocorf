#pragma once
#include <vulkan/vulkan.h>
#include <VkBootstrap.h>
#include <iostream>
#include "Window/Window.h"

class Context
{
public:
    bool InitInstance();
    bool InitPhysdeviceSelector();
    bool InitDevice();
    bool InitGraphVkQueue();
    bool InitGraphQueueFamilyIndex();
    bool InitVulkan();

private:
    vkb::Instance vkb_inst;
    VkInstance instance = VK_NULL_HANDLE;
    vkb::PhysicalDevice phys_device;
    VkDevice device;
    vkb::Device vkb_device;
    vkb::DeviceBuilder device_builder{phys_device};
    VkQueue graphics_queue;
    VkQueue present_queue;
    WindowKhr win;
};