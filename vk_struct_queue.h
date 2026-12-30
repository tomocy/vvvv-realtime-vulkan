#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkSubmitInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkSubmitInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO; };
    }
};
} // namespace vvvv
