#pragma once

#include <vulkan/vulkan.h>
#include <VkBootstrap.h>
#include <Window/Window.h>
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
    WindowKhr winkhr{};
    uint32_t currentFrame = 0;
    int width = 0;
    int height = 0;
};
