#pragma once

#include <concepts>
#include <cstdint>
#include <format>
#include <span>
#include <type_traits>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "result.h"
#include "scoped.h"
#include "vk_result.h" // IWYU pragma: keep
#include "vk_struct.h"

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
} // namespace vvvv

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
            auto props2 = vkStructZero<VkPhysicalDeviceMemoryProperties2>();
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
struct AllocateVkDeviceMemory {
public:
    Result::Either<Scoped<VkDeviceMemory>, Error> operator()() const noexcept
    {
        VkDeviceMemory memory = VK_NULL_HANDLE;
        const auto result = vkAllocateMemory(device, &info, allocator, &memory);
        if (result != VK_SUCCESS) {
            return Result::Error(Error(std::format("{}", result)));
        }

        return Result::OK(Scoped(memory, { .device = device, .allocator = allocator }));
    }

public:
    template <typename F>
        requires std::invocable<F&, AllocateVkDeviceMemory&>
        && std::same_as<std::invoke_result_t<F&, AllocateVkDeviceMemory&>, void>
    AllocateVkDeviceMemory& with(F&& options) noexcept(std::is_nothrow_invocable_v<F&, AllocateVkDeviceMemory&>)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkDevice device = VK_NULL_HANDLE;
    VkMemoryAllocateInfo info = vkStructZero<VkMemoryAllocateInfo>();
    VkAllocationCallbacks* allocator = nullptr;
};
} // namespace vvvv

namespace vvvv {
struct BindVkBufferMemory {
public:
    explicit BindVkBufferMemory(VkDevice device)
        : device(device)
    {
    }

public:
    Error operator()() const noexcept
    {
        const auto result = vkBindBufferMemory2(device, infos.size(), infos.data());
        if (result != VK_SUCCESS) {
            return Error(std::format("{}", result));
        }

        return Error::none();
    }

public:
    template <typename F>
        requires std::invocable<F&, BindVkBufferMemory&>
        && std::same_as<std::invoke_result_t<F&, BindVkBufferMemory&>, void>
    BindVkBufferMemory& with(F&& options) noexcept(std::is_nothrow_invocable_v<F&, BindVkBufferMemory&>)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkDevice device = VK_NULL_HANDLE;
    std::span<const VkBindBufferMemoryInfo> infos;
};
} // namespace vvvv

namespace vvvv {
struct BindVkImageMemory {
public:
    explicit BindVkImageMemory(VkDevice device)
        : device(device)
    {
    }

public:
    Error operator()() const noexcept
    {
        const auto result = vkBindImageMemory2(device, infos.size(), infos.data());
        if (result != VK_SUCCESS) {
            return Error(std::format("{}", result));
        }

        return Error::none();
    }

public:
    template <typename F>
        requires std::invocable<F&, BindVkImageMemory&>
        && std::same_as<std::invoke_result_t<F&, BindVkImageMemory&>, void>
    BindVkImageMemory& with(F&& options) noexcept(std::is_nothrow_invocable_v<F&, BindVkImageMemory&>)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkDevice device = VK_NULL_HANDLE;
    std::span<const VkBindImageMemoryInfo> infos;
};
} // namespace vvvv

namespace vvvv {
struct MapVkDeviceMemory {
public:
    explicit MapVkDeviceMemory(VkDevice device, VkDeviceMemory memory) noexcept
        : device(device)
        , memory(memory)
    {
    }

public:
    [[nodiscard]] Result::Either<Scoped<MappedVkDeviceMemory>, Error> operator()() const noexcept
    {
        void* data = nullptr;
        const auto result = vkMapMemory(device, memory, offset, size, flags, &data);
        if (result != VK_SUCCESS) {
            return Result::Error(Error(std::format("{}", result)));
        }

        return Result::OK(Scoped(MappedVkDeviceMemory { .data = data }, { .device = device, .memory = memory }));
    }

public:
    template <typename F>
        requires std::invocable<F&, MapVkDeviceMemory&>
        && std::same_as<std::invoke_result_t<F&, MapVkDeviceMemory&>, void>
    MapVkDeviceMemory& with(F&& options) noexcept(std::is_nothrow_invocable_v<F&, MapVkDeviceMemory&>)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkDevice device = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkDeviceSize offset = 0;
    VkDeviceSize size = VK_WHOLE_SIZE;
    VkMemoryMapFlags flags = 0;
};
} // namespace vvvv
