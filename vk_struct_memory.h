#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkMemoryAllocateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkMemoryAllocateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkBindBufferMemoryInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkBindBufferMemoryInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BIND_BUFFER_MEMORY_INFO; };
    }
};

template <>
struct VkStructOptions<VkBindImageMemoryInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkBindImageMemoryInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO; };
    }
};

template <>
struct VkStructOptions<VkMemoryRequirements2> {
    static constexpr auto sType() noexcept
    {
        return [](VkMemoryRequirements2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2; };
    }
};

template <>
struct VkStructOptions<VkBufferMemoryRequirementsInfo2> {
    static constexpr auto sType() noexcept
    {
        return [](VkBufferMemoryRequirementsInfo2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_REQUIREMENTS_INFO_2; };
    }
};

template <>
struct VkStructOptions<VkImageMemoryRequirementsInfo2> {
    static constexpr auto sType() noexcept
    {
        return [](VkImageMemoryRequirementsInfo2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2; };
    }
};

template <>
struct VkStructOptions<VkPhysicalDeviceMemoryProperties2> {
    static constexpr auto sType() noexcept
    {
        return [](VkPhysicalDeviceMemoryProperties2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PROPERTIES_2; };
    }
};
} // namespace vvvv
