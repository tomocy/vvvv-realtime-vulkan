#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkApplicationInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkApplicationInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO; };
    }
};

template <>
struct VkStructOptions<VkInstanceCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkInstanceCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO; };
    }
};
} // namespace vvvv
