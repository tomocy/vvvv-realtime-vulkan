#pragma once

#include <vulkan/vulkan_core.h>

#include "scoped_core.h"
#include "vk_memory.h"

namespace vvvv {
template <>
struct ScopedTrait<VkDeviceMemory> {
public:
    struct Owner {
        VkDevice device = VK_NULL_HANDLE;
        VkAllocationCallbacks* allocator = nullptr;
    };

public:
    static void drop(VkDeviceMemory& memory, const Owner& owner)
    {
        if (memory == VK_NULL_HANDLE) {
            return;
        }

        vkFreeMemory(owner.device, memory, owner.allocator);
    }
};

template <typename T>
    requires ScopedConcept<T>
struct ScopedTrait<OnVkDeviceMemory<T>> {
public:
    struct Owner {
        ScopedTrait<T>::Owner value;
        ScopedTrait<VkDeviceMemory>::Owner memory;
    };

public:
    static void drop(OnVkDeviceMemory<T>& v, const Owner& owner)
    {
        ScopedTrait<T>::drop(v.value, owner.value);
        ScopedTrait<VkDeviceMemory>::drop(v.memory, owner.memory);
    }
};

template <>
struct ScopedTrait<MappedVkDeviceMemory> {
public:
    struct Owner {
        VkDevice device = VK_NULL_HANDLE;
        VkDeviceMemory memory = VK_NULL_HANDLE;
    };

public:
    static void drop(MappedVkDeviceMemory& memory, const Owner& owner)
    {
        if (memory.data == nullptr) {
            return;
        }

        vkUnmapMemory(owner.device, owner.memory);
    }
};
} // namespace vvvv
