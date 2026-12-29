#pragma once

#include <cstdint>
#include <vector>
#include <vulkan/vulkan.h>

class FrameCTX
{
public:
    static constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;

    VkCommandPool command_pool = VK_NULL_HANDLE;
    std::vector<VkCommandBuffer> command_buffers;

    std::vector<VkSemaphore> image_available_semaphores;
    std::vector<VkSemaphore> render_finished_semaphores;
    std::vector<VkFence> in_flight_fences;
    std::vector<VkFence> images_in_flight;

    bool Init(VkDevice device, uint32_t graphics_queue_family_index, size_t swapchain_image_count);
    void Destroy(VkDevice device);
};
