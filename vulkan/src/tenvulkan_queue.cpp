#include "tenvulkan_queue.hpp"
#include "GLFW/glfw3.h"
#include "tenvulkan.hpp"
#include "tenvulkan_device.hpp"
#include <cstdint>
#include <vector>
#include <vulkan/vulkan_core.h>

tenvulkan_queue::tenvulkan_queue(tenvulkan* tenvulkan)
    : m_tenvulkan(tenvulkan)
{
}

std::vector<VkQueueFamilyProperties2>
tenvulkan_queue::get_physical_device_queue_family_properties(
    const VkPhysicalDevice& vk_physical_device)
{
    uint32_t queue_family_count{0};
    vkGetPhysicalDeviceQueueFamilyProperties2(vk_physical_device,
                                              &queue_family_count, nullptr);
    auto properties = std::vector<VkQueueFamilyProperties2>(queue_family_count);
    vkGetPhysicalDeviceQueueFamilyProperties2(
        vk_physical_device, &queue_family_count, properties.data());
    return properties;
}
