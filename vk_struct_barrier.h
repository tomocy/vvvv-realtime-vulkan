#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkDependencyInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkDependencyInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO; };
    }
};

template <>
struct VkStructOptions<VkImageMemoryBarrier2> {
    static constexpr auto sType() noexcept
    {
        return [](VkImageMemoryBarrier2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2; };
    }
};

template <>
struct VkStructOptions<VkBufferMemoryBarrier2> {
    static constexpr auto sType() noexcept
    {
        return [](VkBufferMemoryBarrier2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2; };
    }
};
} // namespace vvvv
