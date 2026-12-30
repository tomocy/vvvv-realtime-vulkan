#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkShaderModuleCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkShaderModuleCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO; };
    }

    static auto code(std::span<const std::byte> code) noexcept
    {
        return [code](VkShaderModuleCreateInfo& v) {
            v.codeSize = code.size();
            v.pCode = reinterpret_cast<const uint32_t*>(code.data()); // NOLINT(cppcoreguidelines-pro-type-reinterpret-cast)
        };
    }
};
} // namespace vvvv
