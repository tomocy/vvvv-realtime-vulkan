#pragma once

#include <vulkan/vulkan_core.h>

#include "scoped_core.h"

namespace vvvv {
template <>
struct ScopedTrait<VkCommandPool> {
public:
    struct Owner {
        VkDevice device = VK_NULL_HANDLE;
        VkAllocationCallbacks* allocator = nullptr;
    };

public:
    static void drop(VkCommandPool& commandPool, const Owner& owner)
    {
        if (commandPool == VK_NULL_HANDLE) {
            return;
        }

        vkDestroyCommandPool(owner.device, commandPool, owner.allocator);
    }
};

template <>
struct ScopedTrait<VkCommandBuffer> {
public:
    struct Owner {
        VkDevice device = VK_NULL_HANDLE;
        VkCommandPool commandPool = VK_NULL_HANDLE;
    };

public:
    static void drop(VkCommandBuffer& commandBuffer, const Owner& owner)
    {
        if (commandBuffer == VK_NULL_HANDLE) {
            return;
        }

        vkFreeCommandBuffers(owner.device, owner.commandPool, 1, &commandBuffer);
    }
};
} // namespace vvvv
