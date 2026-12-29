#include "ctx.h"
Context ctx;
bool Context::InitInstance()
{
    vkb::InstanceBuilder builder;
    auto inst_ret = builder.set_app_name("Pannocorf")
                        .request_validation_layers()
                        .use_default_debug_messenger()
                        .build();
    if (!inst_ret)
    {
        std::cerr << "Failed to create Vulkan instance. Error: " << inst_ret.error().message() << '\n';
        return false;
    }
    vkb_inst = inst_ret.value();
    instance = vkb_inst.instance;
    return true;
}

bool Context::InitPhysdeviceSelector()
{
    vkb::PhysicalDeviceSelector selector{vkb_inst};
    auto phys_ret = selector.set_surface(win.surface).select();
    if (!phys_ret)
    {
        std::cerr << "Failed to select Vulkan Physical Device. Error: " << phys_ret.error().message() << '\n';
        return false;
    }
    phys_device = phys_ret.value();
    return true;
}

bool Context::InitDevice()
{
    vkb::DeviceBuilder builder{phys_device};
    auto dev_ret = builder.build();
    if (!dev_ret)
    {
        std::cerr << "Failed to create Vulkan device. Error: " << dev_ret.error().message() << '\n';
        return false;
    }
    vkb_device = dev_ret.value();
    device = vkb_device.device;
    return true;
}

bool Context::InitGraphVkQueue()
{
    InitDevice();
    auto graphics_queue_ret = vkb_device.get_queue(vkb::QueueType::graphics);
    if (!graphics_queue_ret)
    {
        std::cerr << "Failed to get graphics queue. Error: " << graphics_queue_ret.error().message() << '\n';
        return false;
    }
    graphics_queue = graphics_queue_ret.value();
    return true;
}

bool Context::InitGraphQueueFamilyIndex()
{
    auto present_queue_ret = vkb_device.get_queue(vkb::QueueType::present);
    present_queue = present_queue_ret ? present_queue_ret.value() : graphics_queue;

    auto queue_family_index_ret = vkb_device.get_queue_index(vkb::QueueType::graphics);
    if (!queue_family_index_ret)
    {
        std::cerr << "Failed to get graphics queue index. Error: " << queue_family_index_ret.error().message() << '\n';
        return false;
    }
    uint32_t graphics_queue_family_index = queue_family_index_ret.value();
    return true;
}

bool Context::InitVulkan()
{

    if (!InitInstance())
        return false;
    if (!InitPhysdeviceSelector())
        return false;
    if (!InitDevice())
        return false;
    if (!InitGraphVkQueue())
        return false;
    if (!InitGraphQueueFamilyIndex())
        return false;
    return true;
}

bool Context::ClearVulkanCtx()
{
    if (device != VK_NULL_HANDLE)
    {
        vkDeviceWaitIdle(device);
    }

    if (vkb_device.device != VK_NULL_HANDLE)
    {
        vkb::destroy_device(vkb_device);
        vkb_device = {};
        device = VK_NULL_HANDLE;
    }

    if (vkb_inst.instance != VK_NULL_HANDLE)
    {
        vkb::destroy_instance(vkb_inst);
        vkb_inst = {};
        instance = VK_NULL_HANDLE;
    }

    return true;
}
