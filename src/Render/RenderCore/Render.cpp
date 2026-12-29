#include "Render.h"
#include "CtxBase/ctx.h"
#include "CtxMore/FrameCTX.h"
#include "CtxMore/PipelineCTX.h"
#include "CtxMore/SwapchainCTX.h"
#include <iostream>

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
        VkCommandBufferBeginInfo begInfo{};
        begInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

        VkClearValue clearValue = {{{0.0f, 0.0f, 0.0f, 1.0f}}};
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

        VkViewport viewport{0.0f, 0.0f,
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
}

bool VulkanRender::RenderRUN()
{
    if (!RenderContext())
        return false;
    if (!RenderSwapchain())
    {
        Clear();
        return false;
    }
    if (!RenderPipeline())
    {
        Clear();
        return false;
    }
    if (!swapchain.CreateFramebuffers(ctx.GetDevice(), pipeline.render_pass))
    {
        Clear();
        return false;
    }
    if (!RenderFrameSync())
    {
        Clear();
        return false;
    }

    uint32_t currentFrame = 0;

    while (!glfwWindowShouldClose(ctx.GetWindow().window))
    {
        glfwPollEvents();

        vkWaitForFences(
            ctx.GetDevice(), 1, &frame.in_flight_fences[currentFrame], VK_TRUE, UINT64_MAX);

        uint32_t imageIndex = 0;
        VkResult acq = vkAcquireNextImageKHR(
            ctx.GetDevice(),
            swapchain.vkb_swapchain,
            UINT64_MAX,
            frame.image_available_semaphores[currentFrame],
            VK_NULL_HANDLE,
            &imageIndex);

        if (acq == VK_ERROR_OUT_OF_DATE_KHR)
            break;
        if (acq != VK_SUCCESS && acq != VK_SUBOPTIMAL_KHR)
        {
            Clear();
            return false;
        }

        if (frame.images_in_flight[imageIndex] != VK_NULL_HANDLE)
        {
            vkWaitForFences(
                ctx.GetDevice(), 1, &frame.images_in_flight[imageIndex], VK_TRUE, UINT64_MAX);
        }
        frame.images_in_flight[imageIndex] = frame.in_flight_fences[currentFrame];

        vkResetFences(ctx.GetDevice(), 1, &frame.in_flight_fences[currentFrame]);
        vkResetCommandBuffer(frame.command_buffers[currentFrame], 0);

        RecordCommandBuffer(
            frame.command_buffers[currentFrame],
            imageIndex,
            pipeline.render_pass,
            swapchain.framebuffers,
            swapchain.extent,
            pipeline.pipeline);

        VkSemaphore waitSemaphores[] = {frame.image_available_semaphores[currentFrame]};
        VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
        VkSemaphore signalSemaphores[] = {frame.render_finished_semaphores[imageIndex]};

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &frame.command_buffers[currentFrame];
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;

        if (vkQueueSubmit(ctx.GetGraphicsQueue(), 1, &submitInfo, frame.in_flight_fences[currentFrame]) != VK_SUCCESS)
        {
            Clear();
            return false;
        }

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
        {
            Clear();
            return false;
        }

        currentFrame = (currentFrame + 1) % FrameCTX::MAX_FRAMES_IN_FLIGHT;
    }

    Clear();
    return true;
}
