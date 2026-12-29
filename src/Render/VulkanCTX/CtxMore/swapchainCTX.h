#pragma once

#include <vector>
#include <vulkan/vulkan.h>
#include <VkBootstrap.h>

class SwapchainCTX
{
public:
    vkb::Swapchain vkb_swapchain{};
    VkExtent2D extent{};
    VkFormat format = VK_FORMAT_UNDEFINED;

    std::vector<VkImage> images;
    std::vector<VkImageView> image_views;
    std::vector<VkFramebuffer> framebuffers;

    bool Init(VkDevice device, vkb::Device vkb_device, uint32_t width, uint32_t height);
    bool CreateFramebuffers(VkDevice device, VkRenderPass render_pass);
    void DestroyFramebuffers(VkDevice device);
    void Destroy(VkDevice device);
};
