#pragma once

#include <cstdint>
#include <span>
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

    static constexpr auto enabledLayerNames(std::span<const char* const> names) noexcept
    {
        return [names](VkInstanceCreateInfo& v) constexpr {
            v.enabledLayerCount = static_cast<uint32_t>(names.size());
            v.ppEnabledLayerNames = names.data();
        };
    }

    static constexpr auto enabledExtensionNames(std::span<const char* const> names) noexcept
    {
        return [names](VkInstanceCreateInfo& v) constexpr {
            v.enabledExtensionCount = static_cast<uint32_t>(names.size());
            v.ppEnabledExtensionNames = names.data();
        };
    }
};
} // namespace vvvv
