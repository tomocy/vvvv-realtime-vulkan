#pragma once

#include <cstdint>
#include <span>
#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkDeviceCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkDeviceCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO; };
    }

    static constexpr auto queueCreateInfos(std::span<const VkDeviceQueueCreateInfo> infos) noexcept
    {
        return [infos](VkDeviceCreateInfo& v) constexpr {
            v.queueCreateInfoCount = static_cast<uint32_t>(infos.size());
            v.pQueueCreateInfos = infos.data();
        };
    }
};

template <>
struct VkStructOptions<VkDeviceQueueCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkDeviceQueueCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO; };
    }

    static constexpr auto queuePriorities(std::span<const float> priorities) noexcept
    {
        return [priorities](VkDeviceQueueCreateInfo& v) constexpr {
            v.queueCount = static_cast<uint32_t>(priorities.size());
            v.pQueuePriorities = priorities.data();
        };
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
