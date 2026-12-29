#include "SwapchainCTX.h"
#include <iostream>

bool SwapchainCTX::Init(VkDevice device, vkb::Device vkb_device, uint32_t width, uint32_t height)
{
    vkb::SwapchainBuilder builder{vkb_device};
    auto swap_ret = builder.set_desired_extent(width, height).build();
    if (!swap_ret)
    {
        std::cerr << "Swapchain error: " << swap_ret.error().message() << '\n';
        return false;
    }

    vkb_swapchain = swap_ret.value();
    extent = vkb_swapchain.extent;
    format = vkb_swapchain.image_format;

    auto images_ret = vkb_swapchain.get_images();
    if (!images_ret)
    {
        std::cerr << "Failed to get swapchain images: " << images_ret.error().message() << '\n';
        return false;
    }
    images = images_ret.value();

    image_views.resize(images.size());
    for (size_t i = 0; i < images.size(); i++)
    {
        VkImageViewCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        info.image = images[i];
        info.viewType = VK_IMAGE_VIEW_TYPE_2D;
        info.format = format;
        info.components = {
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
            VK_COMPONENT_SWIZZLE_IDENTITY,
        };
        info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        info.subresourceRange.baseMipLevel = 0;
        info.subresourceRange.levelCount = 1;
        info.subresourceRange.baseArrayLayer = 0;
        info.subresourceRange.layerCount = 1;

        if (vkCreateImageView(device, &info, nullptr, &image_views[i]) != VK_SUCCESS)
        {
            std::cerr << "Failed to create image view " << i << '\n';
            return false;
        }
    }

    return true;
}

bool SwapchainCTX::CreateFramebuffers(VkDevice device, VkRenderPass render_pass)
{
    framebuffers.resize(image_views.size());
    for (size_t i = 0; i < image_views.size(); i++)
    {
        VkImageView attachments[] = {image_views[i]};
        VkFramebufferCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        info.renderPass = render_pass;
        info.attachmentCount = 1;
        info.pAttachments = attachments;
        info.width = extent.width;
        info.height = extent.height;
        info.layers = 1;

        if (vkCreateFramebuffer(device, &info, nullptr, &framebuffers[i]) != VK_SUCCESS)
        {
            std::cerr << "Failed to create framebuffer " << i << '\n';
            return false;
        }
    }
    return true;
}

void SwapchainCTX::DestroyFramebuffers(VkDevice device)
{
    for (VkFramebuffer fb : framebuffers)
    {
        if (fb != VK_NULL_HANDLE)
        {
            vkDestroyFramebuffer(device, fb, nullptr);
        }
    }
    framebuffers.clear();
}

void SwapchainCTX::Destroy(VkDevice device)
{
    DestroyFramebuffers(device);

    for (VkImageView view : image_views)
    {
        if (view != VK_NULL_HANDLE)
        {
            vkDestroyImageView(device, view, nullptr);
        }
    }
    image_views.clear();
    images.clear();

    if (vkb_swapchain.swapchain != VK_NULL_HANDLE)
    {
        vkb::destroy_swapchain(vkb_swapchain);
        vkb_swapchain = {};
    }
}
