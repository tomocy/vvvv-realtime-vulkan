#pragma once

#include <concepts>
#include <functional>
#include <type_traits>
#include <vulkan/vulkan_core.h>

#include "vk_struct.h"

namespace vvvv {
struct VkPipelineBarrier {
public:
    void record(VkCommandBuffer commandBuffer) const noexcept
    {
        vkCmdPipelineBarrier2(commandBuffer, &info);
    }

public:
    template <typename F>
        requires std::invocable<F&, VkPipelineBarrier&>
        && std::same_as<std::invoke_result_t<F&, VkPipelineBarrier&>, void>
    VkPipelineBarrier& with(F&& options) noexcept(std::is_nothrow_invocable_v<F&, VkPipelineBarrier&>)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkDependencyInfo info = vkStructZero<VkDependencyInfo>();
};
} // namespace vvvv
