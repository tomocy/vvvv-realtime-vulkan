#pragma once

#include <cstdint>
#include <optional>
#include <vulkan/vulkan_core.h>

namespace vvvv {
template <typename T>
struct OnVkDeviceMemory {
public:
    T value {};
    VkDeviceMemory memory = VK_NULL_HANDLE;
};
} // namespace vvvv

namespace vvvv {
struct MappedVkDeviceMemory {
public:
    void* data = nullptr;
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
