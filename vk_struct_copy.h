#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkCopyImageToBufferInfo2> {
    static constexpr auto sType() noexcept
    {
        return [](VkCopyImageToBufferInfo2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_COPY_IMAGE_TO_BUFFER_INFO_2; };
    }
};

template <>
struct VkStructOptions<VkBufferImageCopy2> {
    static constexpr auto sType() noexcept
    {
        return [](VkBufferImageCopy2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2; };
    }
};
} // namespace vvvv
