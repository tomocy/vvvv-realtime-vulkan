#pragma once

#include <cstdint>
#include <span>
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

    static constexpr auto colorAttachments(std::span<const VkRenderingAttachmentInfo> attachments) noexcept
    {
        return [attachments](VkRenderingInfo& v) constexpr {
            v.colorAttachmentCount = static_cast<uint32_t>(attachments.size());
            v.pColorAttachments = attachments.data();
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
