#pragma once

#include <concepts>
#include <functional>
#include <type_traits>
#include <vulkan/vulkan_core.h>

#include "vk_struct.h"

namespace vvvv {
struct CopyVkImageToVkBuffer {
public:
    void record(VkCommandBuffer commandBuffer) const noexcept
    {
        vkCmdCopyImageToBuffer2(commandBuffer, &info);
    }

public:
    template <typename F>
        requires std::invocable<F&, CopyVkImageToVkBuffer&>
        && std::same_as<std::invoke_result_t<F&, CopyVkImageToVkBuffer&>, void>
    CopyVkImageToVkBuffer& with(F&& options) noexcept(std::is_nothrow_invocable_v<F&, CopyVkImageToVkBuffer&>)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkCopyImageToBufferInfo2 info = vkStructZero<VkCopyImageToBufferInfo2>();
};
} // namespace vvvv
