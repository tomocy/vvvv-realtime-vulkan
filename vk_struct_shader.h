#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkShaderModuleCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkShaderModuleCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO; };
    }
};
} // namespace vvvv
