#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_barrier.h" // IWYU pragma: export
#include "vk_struct_buffer.h" // IWYU pragma: export
#include "vk_struct_command.h" // IWYU pragma: export
#include "vk_struct_copy.h" // IWYU pragma: export
#include "vk_struct_core.h" // IWYU pragma: export
#include "vk_struct_fence.h" // IWYU pragma: export
#include "vk_struct_image.h" // IWYU pragma: export
#include "vk_struct_memory.h" // IWYU pragma: export
#include "vk_struct_pipeline.h" // IWYU pragma: export
#include "vk_struct_queue.h" // IWYU pragma: export
#include "vk_struct_rendering.h" // IWYU pragma: export
#include "vk_struct_shader.h" // IWYU pragma: export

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

template <>
struct VkStructOptions<VkDebugUtilsMessengerCreateInfoEXT> {
    static constexpr auto sType() noexcept
    {
        return [](VkDebugUtilsMessengerCreateInfoEXT& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT; };
    }
};

template <>
struct VkStructOptions<VkQueueFamilyProperties2> {
    static constexpr auto sType() noexcept
    {
        return [](VkQueueFamilyProperties2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2; };
    }
};

template <>
struct VkStructOptions<VkPhysicalDeviceVulkan11Features> {
    static constexpr auto sType() noexcept
    {
        return [](VkPhysicalDeviceVulkan11Features& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES; };
    }
};

template <>
struct VkStructOptions<VkPhysicalDeviceVulkan13Features> {
    static constexpr auto sType() noexcept
    {
        return [](VkPhysicalDeviceVulkan13Features& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES; };
    }
};

template <>
struct VkStructOptions<VkDeviceCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkDeviceCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkDeviceQueueCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkDeviceQueueCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO; };
    }
};

} // namespace vvvv
