#pragma once

#include <cstdint>
#include <vector>
#include <vulkan/vulkan.h>
#include <vector>

class FrameCTX
{
public:
    static constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;

    VkCommandPool command_pool = VK_NULL_HANDLE;
    std::vector<VkCommandBuffer> command_buffers;

    std::vector<VkSemaphore> imageAvailableSemaphores;
    std::vector<VkSemaphore> renderFinishedSemaphores;
    std::vector<VkFence> inFlightFences;
    std::vector<VkFence> imagesInFlight;

    bool InitSync(VkDevice device, uint32_t MAX_FRAMES_IN_FLIGHT);
    void CleanupSync(VkDevice device);
    bool Init(VkDevice device, uint32_t graphics_queue_family_index, size_t swapchain_image_count);
    void Destroy(VkDevice device);
};
