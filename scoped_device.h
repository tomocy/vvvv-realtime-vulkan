#pragma once

#include <vulkan/vulkan_core.h>

#include "scoped_core.h"

namespace vvvv {
template <>
struct ScopedTrait<VkDevice> {
public:
    struct Owner {
        VkAllocationCallbacks* allocator = nullptr;
    };

public:
    static void drop(VkDevice& device, const Owner& owner)
    {
        if (device == VK_NULL_HANDLE) {
            return;
        }

        vkDestroyDevice(device, owner.allocator);
    }
};
} // namespace vvvv
