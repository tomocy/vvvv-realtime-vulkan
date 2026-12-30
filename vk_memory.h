#pragma once

#include <cstdint>
#include <optional>
#include <vulkan/vulkan_core.h>

#include "scoped.h"

namespace vvvv {
template <typename T>
struct OnVkDeviceMemory {
public:
    T value {};
    VkDeviceMemory memory = VK_NULL_HANDLE;
};
} // namespace vvvv

namespace vvvv {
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
} // namespace vvvv

namespace vvvv {
struct MappedVkDeviceMemory {
public:
    void* data = nullptr;
};
} // namespace vvvv

namespace vvvv {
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

namespace vvvv {
[[nodiscard]] inline std::optional<uint32_t> findVkMemoryTypeIndex(
    const VkPhysicalDeviceMemoryProperties& props,
    uint32_t typeBits,
    VkMemoryPropertyFlags propFlags
) noexcept
{
    for (uint32_t i = 0; i < props.memoryTypeCount; ++i) {
        const auto typeMatch = (typeBits & (1U << i)) != 0;
        const auto propMatch = (props.memoryTypes[i].propertyFlags & propFlags) == propFlags;
        if (typeMatch && propMatch) {
            return i;
        }
    }

    return std::nullopt;
}
} // namespace vvvv
