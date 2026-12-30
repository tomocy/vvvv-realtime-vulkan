#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkDeviceCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkDeviceCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkDeviceQueueCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkDeviceQueueCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPhysicalDeviceVulkan11Features> {
    static constexpr auto sType() noexcept
    {
        return [](VkPhysicalDeviceVulkan11Features& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES; };
    }
};

template <>
struct VkStructOptions<VkPhysicalDeviceVulkan13Features> {
    static constexpr auto sType() noexcept
    {
        return [](VkPhysicalDeviceVulkan13Features& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES; };
    }
};
} // namespace vvvv
