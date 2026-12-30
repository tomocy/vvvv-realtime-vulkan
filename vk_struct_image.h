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

    static constexpr auto plain() noexcept
    {
        return [](VkImageCreateInfo& v) constexpr {
            v.mipLevels = 1;
            v.arrayLayers = 1;
            v.samples = VK_SAMPLE_COUNT_1_BIT;
        };
    }
};

template <>
struct VkStructOptions<VkImageViewCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkImageViewCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO; };
    }

    static constexpr auto plain() noexcept
    {
        return [](VkImageViewCreateInfo& v) constexpr {
            v.subresourceRange.levelCount = 1;
            v.subresourceRange.layerCount = 1;
        };
    }
};
} // namespace vvvv
