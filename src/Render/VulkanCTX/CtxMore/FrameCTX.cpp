#include "FrameCTX.h"
#include <iostream>

bool FrameCTX::InitSync(VkDevice device, uint32_t maxFramesInFlight)
{
    if (device == VK_NULL_HANDLE || maxFramesInFlight == 0)
    {
        return false;
    }

    CleanupSync(device);

    imageAvailableSemaphores.resize(maxFramesInFlight, VK_NULL_HANDLE);
    renderFinishedSemaphores.resize(maxFramesInFlight, VK_NULL_HANDLE);
    inFlightFences.resize(maxFramesInFlight, VK_NULL_HANDLE);

    VkSemaphoreCreateInfo semInfo{};
    semInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    VkFenceCreateInfo fenceInfo{};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    for (uint32_t i = 0; i < maxFramesInFlight; ++i)
    {
        if (vkCreateSemaphore(device, &semInfo, nullptr, &imageAvailableSemaphores[i]) != VK_SUCCESS ||
            vkCreateSemaphore(device, &semInfo, nullptr, &renderFinishedSemaphores[i]) != VK_SUCCESS ||
            vkCreateFence(device, &fenceInfo, nullptr, &inFlightFences[i]) != VK_SUCCESS)
        {
            std::cerr << "Failed to create frame sync objects at index " << i << '\n';
            CleanupSync(device);
            return false;
        }
    }

    return true;
}

void FrameCTX::CleanupSync(VkDevice device)
{
    if (device == VK_NULL_HANDLE)
    {
        imageAvailableSemaphores.clear();
        renderFinishedSemaphores.clear();
        inFlightFences.clear();
        return;
    }

    for (VkSemaphore sem : imageAvailableSemaphores)
    {
        if (sem != VK_NULL_HANDLE)
        {
            vkDestroySemaphore(device, sem, nullptr);
        }
    }
    imageAvailableSemaphores.clear();

    for (VkSemaphore sem : renderFinishedSemaphores)
    {
        if (sem != VK_NULL_HANDLE)
        {
            vkDestroySemaphore(device, sem, nullptr);
        }
    }
    renderFinishedSemaphores.clear();

    for (VkFence fence : inFlightFences)
    {
        if (fence != VK_NULL_HANDLE)
        {
            vkDestroyFence(device, fence, nullptr);
        }
    }
    inFlightFences.clear();
    imagesInFlight.clear();
}
bool FrameCTX::Init(VkDevice device, uint32_t graphics_queue_family_index, size_t swapchain_image_count)
{
    if (device == VK_NULL_HANDLE || swapchain_image_count == 0)
    {
        return false;
    }

    Destroy(device);

    VkCommandPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    poolInfo.queueFamilyIndex = graphics_queue_family_index;
    poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;

    if (vkCreateCommandPool(device, &poolInfo, nullptr, &command_pool) != VK_SUCCESS)
    {
        return false;
    }

    command_buffers.resize(swapchain_image_count, VK_NULL_HANDLE);

    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool = command_pool;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = static_cast<uint32_t>(swapchain_image_count);

    if (vkAllocateCommandBuffers(device, &allocInfo, command_buffers.data()) != VK_SUCCESS)
    {
        Destroy(device);
        return false;
    }

    imagesInFlight.assign(swapchain_image_count, VK_NULL_HANDLE);

    return true;
}

void FrameCTX::Destroy(VkDevice device)
{
    imagesInFlight.clear();
    command_buffers.clear();

    if (device != VK_NULL_HANDLE && command_pool != VK_NULL_HANDLE)
    {
        vkDestroyCommandPool(device, command_pool, nullptr);
    }
    command_pool = VK_NULL_HANDLE;
}
