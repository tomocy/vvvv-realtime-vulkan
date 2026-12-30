#pragma once

#include <cstdint>
#include <type_traits>
#include <vector>
#include <vulkan/vulkan_core.h>

#include "vk_struct.h"

namespace vvvv {
struct EnumerateVkQueueFamilyProperties {
public:
    explicit EnumerateVkQueueFamilyProperties(VkPhysicalDevice physicalDevice) noexcept
        : physicalDevice(physicalDevice)
    {
    }

public:
    [[nodiscard]] std::vector<VkQueueFamilyProperties2> operator()() const noexcept
    {
        uint32_t count = 0;
        vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &count, nullptr);

        std::vector<VkQueueFamilyProperties2> props(count, vkStruct<VkQueueFamilyProperties2>());
        vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &count, props.data());

        return props;
    }

public:
    template <typename F>
        requires std::is_nothrow_invocable_v<F&, EnumerateVkQueueFamilyProperties&>
    EnumerateVkQueueFamilyProperties& with(F f) noexcept
    {
        f(*this);
        return *this;
    }

public:
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
};
} // namespace vvvv

namespace vvvv {
[[nodiscard]] inline std::vector<VkQueueFamilyProperties2> enumerateVkQueueFamilyProperties(VkPhysicalDevice physicalDevice)
{
    uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &count, nullptr);

    std::vector<VkQueueFamilyProperties2> props(count, vkStruct<VkQueueFamilyProperties2>());
    vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &count, props.data());

    return props;
}
} // namespace vvvv
