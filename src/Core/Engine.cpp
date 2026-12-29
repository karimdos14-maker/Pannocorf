#include "Engine.h"
#include "../Render/RenderCore/Render.h"
int EngineCore::engineCycle()
{
    VulkanRender VkR;

    VkR.RenderRUN();

    return 0;
}