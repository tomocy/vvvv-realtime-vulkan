#pragma once

#include <cstdint>
#include <span>
#include <vulkan/vulkan_core.h>

#include "core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkQueueFamilyProperties2> {
    static constexpr auto sType() noexcept
    {
        return [](VkQueueFamilyProperties2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2; };
    }
};

template <>
struct VkStructOptions<VkSubmitInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkSubmitInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO; };
    }

    static constexpr auto commandBuffers(std::span<const VkCommandBuffer> buffers) noexcept
    {
        return [buffers](VkSubmitInfo& v) constexpr {
            v.commandBufferCount = static_cast<uint32_t>(buffers.size());
            v.pCommandBuffers = buffers.data();
        };
    }
};
} // namespace vvvv
