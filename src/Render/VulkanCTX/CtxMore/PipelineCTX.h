#pragma once

#include <string>
#include <vulkan/vulkan.h>

class PipelineCTX
{
public:
    VkRenderPass render_pass = VK_NULL_HANDLE;
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkPipeline pipeline = VK_NULL_HANDLE;

    bool Init(
        VkDevice device,
        VkFormat color_format,
        const std::string &vert_spv_path,
        const std::string &frag_spv_path);
    void Destroy(VkDevice device);
};
