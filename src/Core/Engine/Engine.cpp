#include "Engine.h"

int EngineCore::engineCycle()
{
    VulkanRender VkR;

    VkR.RenderRUN();

    return 0;
}