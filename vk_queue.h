#pragma once

#include <cstdint>
#include <vector>
#include <vulkan/vulkan_core.h>

#include "vk_struct.h"

namespace vvvv {
[[nodiscard]] inline std::vector<VkQueueFamilyProperties2> enumerateVkQueueFamilyProperties(VkPhysicalDevice physicalDevice)
{
    uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &count, nullptr);

    std::vector<VkQueueFamilyProperties2> props(count, vkStruct<VkQueueFamilyProperties2>());
    vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &count, props.data());

    return props;
}
} // namespace vvvv
