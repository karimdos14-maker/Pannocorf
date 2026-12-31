#include "Render.h"
#include "CtxBase/ctx.h"
#include "CtxMore/FrameCTX.h"
#include "CtxMore/PipelineCTX.h"
#include "CtxMore/SwapchainCTX.h"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <iostream>
#include <vector>

namespace
{
    void RecordCommandBuffer(
        VkCommandBuffer commandBuffer,
        uint32_t imageIndex,
        VkRenderPass renderPass,
        const std::vector<VkFramebuffer> &swapFrameBuffers,
        VkExtent2D swapchainExtent,
        VkPipeline graphicsPipeline)
    {
        if (imageIndex >= swapFrameBuffers.size())
            return;

        VkCommandBufferBeginInfo begInfo{};
        begInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        begInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

        VkClearValue clearValue{};
        clearValue.color = {{0.0f, 0.0f, 0.0f, 1.0f}};

        vkBeginCommandBuffer(commandBuffer, &begInfo);

        VkRenderPassBeginInfo beginInfoPass{};
        beginInfoPass.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        beginInfoPass.renderPass = renderPass;
        beginInfoPass.framebuffer = swapFrameBuffers[imageIndex];
        beginInfoPass.renderArea.offset = {0, 0};
        beginInfoPass.renderArea.extent = swapchainExtent;
        beginInfoPass.clearValueCount = 1;
        beginInfoPass.pClearValues = &clearValue;

        vkCmdBeginRenderPass(commandBuffer, &beginInfoPass, VK_SUBPASS_CONTENTS_INLINE);
        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline);

        VkViewport viewport{
            0.0f, 0.0f,
            static_cast<float>(swapchainExtent.width),
            static_cast<float>(swapchainExtent.height),
            0.0f, 1.0f};
        vkCmdSetViewport(commandBuffer, 0, 1, &viewport);

        VkRect2D scissor{{0, 0}, swapchainExtent};
        vkCmdSetScissor(commandBuffer, 0, 1, &scissor);

        vkCmdDraw(commandBuffer, 3, 1, 0, 0);
        vkCmdEndRenderPass(commandBuffer);
        vkEndCommandBuffer(commandBuffer);
    }
} // namespace

bool VulkanRender::RenderRUN()
{
    // vulkan ctx
    if (!winkhr.InitWindow())
        return false;

    GLFWwindow *window = winkhr.window;
    if (!window)
        return false;

    ctx.InitInstance();
    if (!ctx.InitSurface(window))
        return false;

    ctx.InitPhysdeviceSelector();
    ctx.InitDevice();
    ctx.InitGraphVkQueue();
    ctx.InitGraphQueueFamilyIndex();
    glfwGetFramebufferSize(window, &width, &height);
    if (!swapchain.Init(
            ctx.GetDevice(),
            ctx.GetVkbDevice(),
            static_cast<uint32_t>(width),
            static_cast<uint32_t>(height)))
    {
        return false;
    }
    if (!pipeline.Init(ctx.GetDevice(), swapchain.format, "shaders/vert.spv", "shaders/frag.spv"))
    {
        return false;
    }

    swapchain.CreateFramebuffers(ctx.GetDevice(), pipeline.render_pass);
    frame.InitSync(ctx.GetDevice(), FrameCTX::MAX_FRAMES_IN_FLIGHT);
    if (!frame.Init(ctx.GetDevice(), ctx.GetGraphicsQueueFamilyIndex(), swapchain.images.size()))
    {
        return false;
    }

    // Cycle
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        vkWaitForFences(
            ctx.GetDevice(), 1, &frame.inFlightFences[currentFrame], VK_TRUE, UINT64_MAX);

        uint32_t imageIndex = 0;
        VkResult acq = vkAcquireNextImageKHR(
            ctx.GetDevice(),
            swapchain.vkb_swapchain.swapchain,
            UINT64_MAX,
            frame.imageAvailableSemaphores[currentFrame],
            VK_NULL_HANDLE,
            &imageIndex);

        if (acq == VK_ERROR_OUT_OF_DATE_KHR)
            break;
        if (acq != VK_SUCCESS && acq != VK_SUBOPTIMAL_KHR)
            return false;

        if (frame.imagesInFlight[imageIndex] != VK_NULL_HANDLE)
        {
            vkWaitForFences(
                ctx.GetDevice(), 1, &frame.imagesInFlight[imageIndex], VK_TRUE, UINT64_MAX);
        }
        frame.imagesInFlight[imageIndex] = frame.inFlightFences[currentFrame];

        vkResetFences(ctx.GetDevice(), 1, &frame.inFlightFences[currentFrame]);
        vkResetCommandBuffer(frame.command_buffers[currentFrame], 0);

        RecordCommandBuffer(
            frame.command_buffers[currentFrame],
            imageIndex,
            pipeline.render_pass,
            swapchain.framebuffers,
            swapchain.extent,
            pipeline.pipeline);

        VkSemaphore waitSemaphores[] = {frame.imageAvailableSemaphores[currentFrame]};
        VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
        VkSemaphore signalSemaphores[] = {frame.renderFinishedSemaphores[currentFrame]};

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &frame.command_buffers[currentFrame];
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;

        if (vkQueueSubmit(ctx.GetGraphicsQueue(), 1, &submitInfo, frame.inFlightFences[currentFrame]) != VK_SUCCESS)
            return false;

        VkSwapchainKHR swapchains[] = {swapchain.vkb_swapchain.swapchain};
        VkPresentInfoKHR presentInfo{};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        presentInfo.waitSemaphoreCount = 1;
        presentInfo.pWaitSemaphores = signalSemaphores;
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = swapchains;
        presentInfo.pImageIndices = &imageIndex;

        VkResult pres = vkQueuePresentKHR(ctx.GetPresentQueue(), &presentInfo);
        if (pres == VK_ERROR_OUT_OF_DATE_KHR || pres == VK_SUBOPTIMAL_KHR)
            break;
        if (pres != VK_SUCCESS)
            return false;

        currentFrame = (currentFrame + 1) % FrameCTX::MAX_FRAMES_IN_FLIGHT;
    }

    vkDeviceWaitIdle(ctx.GetDevice());
    frame.CleanupSync(ctx.GetDevice());
    frame.Destroy(ctx.GetDevice());
    swapchain.Destroy(ctx.GetDevice());
    pipeline.Destroy(ctx.GetDevice());
    return true;
}
