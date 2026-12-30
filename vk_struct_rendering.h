#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkRenderingInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkRenderingInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_RENDERING_INFO; };
    }

    static constexpr auto plain() noexcept
    {
        return [](VkRenderingInfo& v) constexpr {
            v.layerCount = 1;
        };
    }
};

template <>
struct VkStructOptions<VkRenderingAttachmentInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkRenderingAttachmentInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO; };
    }
};
} // namespace vvvv
