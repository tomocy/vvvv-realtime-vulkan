#pragma once

#include <cstdint>
#include <utility>
#include <vector>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "result.h"
#include "vk_result.h"

namespace vvvv {
[[nodiscard]] inline Result::Either<std::vector<VkPhysicalDevice>, Error> enumerateVkPhysicalDevices(VkInstance instance)
{
    uint32_t count = 0;
    {
        const auto r = vkEnumeratePhysicalDevices(instance, &count, nullptr);
        if (r != VK_SUCCESS) {
            return Result::Error(Error::wrap("counting VkPhysicalDevices", vkResultError(r)));
        }
    }

    std::vector<VkPhysicalDevice> devices(count);
    {
        const auto r = vkEnumeratePhysicalDevices(instance, &count, devices.data());
        if (r != VK_SUCCESS) {
            return Result::Error(Error::wrap("listing VkPhysicalDevices", vkResultError(r)));
        }
    }

    return Result::OK(std::move(devices));
}
} // namespace vvvv
