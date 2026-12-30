#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkFenceCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkFenceCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO; };
    }
};
} // namespace vvvv
