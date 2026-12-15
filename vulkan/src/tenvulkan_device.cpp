#include "tenvulkan_device.hpp"
#include "tentrillion_constants.hpp"
#include "tenvulkan.hpp"
#include "tenvulkan_errors.hpp"
#include <map>
#include <queue>
#include <vector>

/**
 * The amount of points that a DISCRETE GPU receives when the TenTrillion automatically picks graphics cards.
 */
constexpr uint32_t TENTRILLION_DISCRETE_GPU_POINTS{600};

/**
 * The amount of points that a INTEGRATED GPU receives when the TenTrillion automatically picks graphics cards.
 */
constexpr uint32_t TENTRILLION_INTEGRATED_GPU_POINTS{400};

/**
 * The amount of points that OTHER GRAPHICS CARDS receives when the TenTrillion automatically picks graphics cards.
 */
constexpr uint32_t TENTRILLION_OTHER_GPU_POINTS{200};

tenvulkan_device::tenvulkan_device(class tenvulkan* tenvulkan_pointer, class tenvulkan_queue* tenvulkan_queue)
{
    if (tenvulkan_pointer == nullptr)
        throw tentrillion_reference_is_null(
            "tenvulkan reference isn't defined.");

    this->m_tenvulkan = tenvulkan_pointer;
    this->m_tenvulkan_queue = tenvulkan_queue;

    // After the vulkan device manager is created, tell it to scan the available
    // devices.
    this->scan_available_vk_devices();
}

tenvulkan_device::~tenvulkan_device() = default;

VkDevice m_tentrillion_internal_create_vk_device(VkPhysicalDevice physical_device)
{
}

/**
 * Creates a VkDevice using an automated process to detect the best graphics adapter.
 * @return
 */
VkDevice tenvulkan_device::vk_create_device()
{
    using candidate_pair = std::pair<int, tenvulkan_physical_device_properties*>;
    struct candidate_pair_comparison
    {
        bool operator()(const candidate_pair& a, const candidate_pair& b) const
        {
            return a.first < b.first;
        }
    };

    std::priority_queue<candidate_pair, std::vector<candidate_pair>, candidate_pair_comparison>
        candidate_comparison_queue{};

    for (const auto& physical_device : this->vk_physical_devices)
    {
        tenvulkan_physical_device_properties current_device_properties{
            .vk_physical_device_reference = physical_device,
        };

        VkPhysicalDeviceProperties2 vk_physical_device_properties{
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2
        };
        vkGetPhysicalDeviceProperties2(physical_device, &vk_physical_device_properties);

        // Query all the existing properties and information about the specific device.
#ifdef __linux__
        VkPhysicalDeviceDrmPropertiesEXT vk_physical_device_drm_properties{
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRM_PROPERTIES_EXT,
            .pNext = &vk_physical_device_properties
        };
#endif

        VkPhysicalDeviceDriverProperties vk_physical_device_driver_properties{
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES,
#ifdef __linux__
            .pNext = &vk_physical_device_drm_properties
#else
            .pNext = &vk_physical_device_properties
#endif
        };

        VkPhysicalDeviceFeatures2 vk_physical_device_features{
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
            .pNext = &vk_physical_device_driver_properties
        };
        vkGetPhysicalDeviceFeatures2(physical_device, &vk_physical_device_features);

        // Query the VK_QUEUE_GRAPHICS_BIT support from the driver.
        std::vector<VkQueueFamilyProperties2> current_family_properties =
            tenvulkan_queue::get_physical_device_queue_family_properties(physical_device);


        // Check if the graphics device supports at least Vulkan 1.3, otherwise the device is skipped!
        if (auto received_vk_queue_support = std::find_if(current_family_properties.begin(),
                                                          current_family_properties.end(),
                                                          [](const VkQueueFamilyProperties2& inner_pr)
                                                          {
                                                              return inner_pr.queueFamilyProperties.queueFlags &
                                                                  VK_QUEUE_GRAPHICS_BIT;
                                                          }); received_vk_queue_support == current_family_properties.
            end() || !vk_physical_device_features.features.
                                                  geometryShader ||
            vk_physical_device_properties.properties.apiVersion
            < VK_API_VERSION_1_3)
            continue;
        else
        {
            current_device_properties.vk_queue_family_properties_reference = *received_vk_queue_support;
        }


        // Add the current specified device to the queue.
        // Discrete GPUs are often better compared to Integrated graphics cards, so they get higher points.
        uint32_t applied_bonus{0};
        switch (vk_physical_device_properties.properties.deviceType)
        {
        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
            applied_bonus = TENTRILLION_DISCRETE_GPU_POINTS;
            break;
        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
            applied_bonus = TENTRILLION_INTEGRATED_GPU_POINTS;
            break;
        default:
            applied_bonus = TENTRILLION_OTHER_GPU_POINTS;
            break;
        }

        // The TenTrillion's Math Library has specialized bindings for NVIDIA or any other DRIVER.
        // Due to this, the driver of the device must be recorded.
        current_device_properties.driver_identification = vk_physical_device_driver_properties.driverID;
#ifdef __linux__
        // This marks if the specified GPU device supports DRM.
        // If the TenTrillion firstly sets DRM to TRUE, and then the only GPU device reports no DRM, the DRM features will be disabled.

        current_device_properties.physical_device_supports_drm = vk_physical_device_drm_properties.hasRender &&
            vk_physical_device_drm_properties.hasPrimary;
#endif

        candidate_comparison_queue.emplace(applied_bonus, &current_device_properties);
    }

    if (!candidate_comparison_queue.empty())
        return m_tentrillion_internal_create_vk_device(
            candidate_comparison_queue.top().second->vk_physical_device_reference
        );

    throw tentrillion_no_vulkan_device_available("No vulkan device was was able to be created!");
}

VkDevice tenvulkan_device::vk_create_device(const int& device_id)
{
    // TODO
}

VkPhysicalDevice
tenvulkan_device::fetch_vk_physical_device(const uint32_t& device_id) const
{
    return this->vk_physical_devices[device_id];
}

void tenvulkan_device::scan_available_vk_devices()
{
    // Tell the Vulkan driver to scan the available devices to find all of
    // them that the TenTrillion Game Engine can use.

    uint32_t device_count{0};
    const VkInstance& vk_instance = this->m_tenvulkan->get_vk_instance();

    vkEnumeratePhysicalDevices(vk_instance, &device_count, nullptr);
    this->vk_physical_devices.resize(device_count);
    vkEnumeratePhysicalDevices(vk_instance, &device_count,
                               this->vk_physical_devices.data());
}
