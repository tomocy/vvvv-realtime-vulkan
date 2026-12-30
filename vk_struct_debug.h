#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkDebugUtilsMessengerCreateInfoEXT> {
    static constexpr auto sType() noexcept
    {
        return [](VkDebugUtilsMessengerCreateInfoEXT& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT; };
    }
};
} // namespace vvvv
