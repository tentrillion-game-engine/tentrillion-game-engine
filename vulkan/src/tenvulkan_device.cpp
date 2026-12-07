#include "tenvulkan_device.hpp"
#include "tentrillion_constants.hpp"
#include "tenvulkan.hpp"
#include "tenvulkan_errors.hpp"
#include <cstdint>
#include <stdexcept>
#include <vector>

tenvulkan_device::tenvulkan_device(class tenvulkan *tenvulkan_pointer) {
	if (tenvulkan_pointer == nullptr)
		throw tentrillion_reference_is_null(
			"tenvulkan reference isn't defined.");

	this->m_tenvulkan = tenvulkan_pointer;

	// After the vulkan device manager is created, tell it to scan the available
	// devices.
	this->scan_available_vk_devices();
}

tenvulkan_device::~tenvulkan_device() = default;

bool tenvulkan_device::vk_create_device() {

	for (const auto& physical_device : this->vk_physical_devices) {
		tenvulkan_physical_device_properties tenvulkan_device_properties{};

		VkPhysicalDeviceProperties2 vk_physical_device_properties{
			.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2
		};
		vkGetPhysicalDeviceProperties2(physical_device, &vk_physical_device_properties);

		// Query all the existing properties and information about the specific device.
#ifdef __linux__
		VkPhysicalDeviceDrmPropertiesEXT vk_physical_device_drm_properties{
			.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRM_PROPERTIES_EXT
		};
#endif

		VkPhysicalDeviceDriverProperties vk_physical_device_driver_properties{
			.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES,
#ifdef __linux__
			.pNext = &vk_physical_device_drm_properties
#endif
		};

		VkPhysicalDeviceFeatures2 vk_physical_device_features{
			.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
			.pNext = &vk_physical_device_driver_properties
		};
		vkGetPhysicalDeviceFeatures2(physical_device, &vk_physical_device_features);


		if (!vk_physical_device_features.features.geometryShader)
			continue;

		// The TenTrillion's Math Library has specialized bindings for NVIDIA or any other DRIVER.
		// Due to this, the driver of the device must be recorded.
		tenvulkan_device_properties.driver_identification = vk_physical_device_driver_properties.driverID;
#ifdef __linux__
		// This marks if the specified GPU device supports DRM.
		// If the TenTrillion firstly sets DRM to TRUE, and then the only GPU device reports no DRM, the DRM features will be disabled.

		tenvulkan_device_properties.physical_device_supports_drm = vk_physical_device_drm_properties.hasRender && vk_physical_device_drm_properties.hasPrimary;
#endif

	}
}
bool tenvulkan_device::vk_create_device(const int &device_id) {

	return true;
}

VkPhysicalDevice
tenvulkan_device::fetch_vk_physical_device(const uint32_t &device_id) const {
	return this->vk_physical_devices[device_id];
}

void tenvulkan_device::scan_available_vk_devices() {
	// Tell the Vulkan driver to scan the available devices to find all of
	// them that the TenTrillion Game Engine can use.

	uint32_t device_count{0};
	const VkInstance& vk_instance = this->m_tenvulkan->get_vk_instance();

	vkEnumeratePhysicalDevices(vk_instance, &device_count, nullptr);
	this->vk_physical_devices.resize(device_count);
	vkEnumeratePhysicalDevices(vk_instance, &device_count,
							   this->vk_physical_devices.data());
}
