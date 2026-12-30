#pragma once

#include <concepts>
#include <cstdint>
#include <format>
#include <optional>
#include <type_traits>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "result.h"
#include "scoped.h"
#include "vk_result.h" // IWYU pragma: keep
#include "vk_struct.h"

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
struct FindVkDeviceMemoryTypeIndex {
public:
    explicit FindVkDeviceMemoryTypeIndex(VkPhysicalDevice physicalDevice)
        : physicalDevice(physicalDevice)
    {
    }

public:
    Result::Either<uint32_t, Error> operator()() const noexcept
    {
        VkPhysicalDeviceMemoryProperties props {};
        {
            auto props2 = vkStruct<VkPhysicalDeviceMemoryProperties2>();
            vkGetPhysicalDeviceMemoryProperties2(physicalDevice, &props2);
            props = props2.memoryProperties;
        }

        for (uint32_t i = 0; i < props.memoryTypeCount; ++i) {
            const auto typeMatch = (typeBits & (1U << i)) != 0;
            const auto propMatch = (props.memoryTypes[i].propertyFlags & propFlags) == propFlags;
            if (typeMatch && propMatch) {
                return Result::OK(i);
            }
        }

        return Result::Error(Error(std::format("no suitable VkDeviceMemory type index (typeBits: {}, propFlags: {})", typeBits, propFlags)));
    }

public:
    template <typename F>
        requires std::invocable<F&, FindVkDeviceMemoryTypeIndex&>
        && std::same_as<std::invoke_result_t<F&, FindVkDeviceMemoryTypeIndex&>, void>
    FindVkDeviceMemoryTypeIndex& with(F&& options) noexcept(std::is_nothrow_invocable_v<F&, FindVkDeviceMemoryTypeIndex&>)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    uint32_t typeBits = 0;
    VkMemoryPropertyFlags propFlags = 0;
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
