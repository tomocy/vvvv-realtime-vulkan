#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkBufferCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkBufferCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO; };
    }
};
} // namespace vvvv
