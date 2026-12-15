#ifndef TENTRILLIONGAMEENGINE_TENVULKANQUEUE_HPP
#define TENTRILLIONGAMEENGINE_TENVULKANQUEUE_HPP

#include <unordered_map>
#include <vector>
#include <volk.h>

class tenvulkan;

class tenvulkan_queue
{
public:
    explicit tenvulkan_queue(tenvulkan* tenvulkan);

    /**
    * @brief Attempts to get the queue family properties
    *
    * @param vk_physical_device
    * @return VkQueueFamilyProperties2
    */
    static std::vector<VkQueueFamilyProperties2>
    get_physical_device_queue_family_properties(
        const VkPhysicalDevice& vk_physical_device);

private:
    tenvulkan* m_tenvulkan;


    /**
     * @brief The current Vulkan Queue Family set. The TenTrillion will
     * create at least 2 Queue Families containing the usual graphics queue
     * and the compute queue for compute shaders.
     */
    std::unordered_map<int, VkQueue> queues;
};

#endif
