#pragma once

#include <vulkan/vulkan_core.h>

#include "scoped_core.h"

namespace vvvv {
template <>
struct ScopedTrait<VkInstance> {
public:
    struct Owner {
        VkAllocationCallbacks* allocator = nullptr;
    };

public:
    static void drop(VkInstance& instance, const Owner& owner)
    {
        if (instance == VK_NULL_HANDLE) {
            return;
        }

        vkDestroyInstance(instance, owner.allocator);
    }
};
} // namespace vvvv
