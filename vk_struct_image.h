#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkImageCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkImageCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO; };
    }
};
} // namespace vvvv
