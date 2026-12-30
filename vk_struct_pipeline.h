#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkPipelineLayoutCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineLayoutCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPipelineRenderingCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineRenderingCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO; };
    }
};
} // namespace vvvv
