#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkCommandPoolCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkCommandPoolCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkCommandBufferAllocateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkCommandBufferAllocateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkCommandBufferBeginInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkCommandBufferBeginInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO; };
    }
};
} // namespace vvvv
