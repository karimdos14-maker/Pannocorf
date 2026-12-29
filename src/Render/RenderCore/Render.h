#pragma once

#include <vulkan/vulkan.h>
#include <VkBootstrap.h>
#include "CtxBase/ctx.h"
#include "CtxMore/SwapchainCTX.h"
#include "CtxMore/PipelineCTX.h"
#include "CtxMore/FrameCTX.h"

class VulkanRender
{
public:
    bool RenderRUN();

private:
    Context ctx{};
    SwapchainCTX swapchain{};
    PipelineCTX pipeline{};
    FrameCTX frame{};

    bool RenderContext();
    bool RenderSwapchain();
    bool RenderPipeline();
    bool RenderFrameSync();
    bool Clear();
};
