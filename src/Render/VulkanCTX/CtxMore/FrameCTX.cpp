#include "FrameCTX.h"
#include <iostream>

bool FrameCTX::Init(VkDevice device, uint32_t graphics_queue_family_index, size_t swapchain_image_count)
{
    VkCommandPoolCreateInfo pool_info{};
    pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    pool_info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    pool_info.queueFamilyIndex = graphics_queue_family_index;

    if (vkCreateCommandPool(device, &pool_info, nullptr, &command_pool) != VK_SUCCESS)
    {
        std::cerr << "Failed to create command pool\n";
        return false;
    }

    command_buffers.resize(MAX_FRAMES_IN_FLIGHT);

    VkCommandBufferAllocateInfo alloc_info{};
    alloc_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    alloc_info.commandPool = command_pool;
    alloc_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    alloc_info.commandBufferCount = MAX_FRAMES_IN_FLIGHT;

    if (vkAllocateCommandBuffers(device, &alloc_info, command_buffers.data()) != VK_SUCCESS)
    {
        std::cerr << "Failed to allocate command buffers\n";
        Destroy(device);
        return false;
    }

    image_available_semaphores.resize(MAX_FRAMES_IN_FLIGHT);
    in_flight_fences.resize(MAX_FRAMES_IN_FLIGHT);

    render_finished_semaphores.resize(swapchain_image_count);
    images_in_flight.assign(swapchain_image_count, VK_NULL_HANDLE);

    VkSemaphoreCreateInfo sem_info{};
    sem_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    VkFenceCreateInfo fence_info{};
    fence_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fence_info.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    for (uint32_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
    {
        if (vkCreateSemaphore(device, &sem_info, nullptr, &image_available_semaphores[i]) != VK_SUCCESS ||
            vkCreateFence(device, &fence_info, nullptr, &in_flight_fences[i]) != VK_SUCCESS)
        {
            std::cerr << "Failed to create frame sync objects\n";
            Destroy(device);
            return false;
        }
    }

    for (size_t i = 0; i < swapchain_image_count; i++)
    {
        if (vkCreateSemaphore(device, &sem_info, nullptr, &render_finished_semaphores[i]) != VK_SUCCESS)
        {
            std::cerr << "Failed to create render finished semaphore\n";
            Destroy(device);
            return false;
        }
    }

    return true;
}

void FrameCTX::Destroy(VkDevice device)
{
    for (VkSemaphore sem : render_finished_semaphores)
    {
        if (sem != VK_NULL_HANDLE)
            vkDestroySemaphore(device, sem, nullptr);
    }
    render_finished_semaphores.clear();
    images_in_flight.clear();

    for (VkSemaphore sem : image_available_semaphores)
    {
        if (sem != VK_NULL_HANDLE)
            vkDestroySemaphore(device, sem, nullptr);
    }
    image_available_semaphores.clear();

    for (VkFence fence : in_flight_fences)
    {
        if (fence != VK_NULL_HANDLE)
            vkDestroyFence(device, fence, nullptr);
    }
    in_flight_fences.clear();

    if (!command_buffers.empty() && command_pool != VK_NULL_HANDLE)
    {
        vkFreeCommandBuffers(
            device,
            command_pool,
            static_cast<uint32_t>(command_buffers.size()),
            command_buffers.data());
    }
    command_buffers.clear();

    if (command_pool != VK_NULL_HANDLE)
    {
        vkDestroyCommandPool(device, command_pool, nullptr);
        command_pool = VK_NULL_HANDLE;
    }
}
