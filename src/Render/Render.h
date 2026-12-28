#pragma once
#include <vulkan/vulkan.h>
#include <VkBootstrap.h>
class VulkanRender
{
public:
    bool RenderRUN();

private:
    bool RenderWindow();
    bool RenderContext();
    bool RenderSwapchain();
    bool RenderPipeline();
    bool RenderFrameSync();
    bool Clear();
};