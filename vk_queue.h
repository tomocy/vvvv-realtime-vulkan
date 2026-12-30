#pragma once

#include <cstdint>
#include <optional>
#include <span>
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

namespace vvvv {
[[nodiscard]] inline std::optional<uint32_t> findVkQueueFamilyIndex(
    std::span<const VkQueueFamilyProperties2> props,
    VkQueueFlags queueFlags
) noexcept
{
    for (uint32_t i = 0; i < props.size(); ++i) {
        const auto flagsMatch = (props[i].queueFamilyProperties.queueFlags & queueFlags) == queueFlags;
        if (flagsMatch) {
            return i;
        }
    }

    return std::nullopt;
}
} // namespace vvvv
