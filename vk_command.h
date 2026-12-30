#pragma once

#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "vk_result.h"

namespace vvvv {
template <typename F>
    requires std::invocable<F&, VkCommandBuffer>
    && std::same_as<std::invoke_result_t<F&, VkCommandBuffer>, void>
[[nodiscard]] Error withVkCommandBufferRecording(
    VkCommandBuffer commandBuffer,
    const VkCommandBufferBeginInfo& info,
    F&& f
) noexcept(std::is_nothrow_invocable_v<F&, VkCommandBuffer>)
{
    {
        const auto r = vkBeginCommandBuffer(commandBuffer, &info);
        if (r != VK_SUCCESS) {
            return Error::wrap("beginning VkCommandBuffer", vkResultError(r));
        }
    }

    std::invoke(std::forward<F>(f), commandBuffer);

    {
        const auto r = vkEndCommandBuffer(commandBuffer);
        if (r != VK_SUCCESS) {
            return Error::wrap("ending VkCommandBuffer", vkResultError(r));
        }
    }

    return Error::none();
}
} // namespace vvvv

namespace vvvv {
template <typename F>
    requires std::invocable<F&, VkCommandBuffer>
    && std::same_as<std::invoke_result_t<F&, VkCommandBuffer>, void>
void withVkRendering(
    VkCommandBuffer commandBuffer,
    const VkRenderingInfo& info,
    F&& f
) noexcept(std::is_nothrow_invocable_v<F&, VkCommandBuffer>)
{
    vkCmdBeginRendering(commandBuffer, &info);

    std::invoke(std::forward<F>(f), commandBuffer);

    vkCmdEndRendering(commandBuffer);
}
} // namespace vvvv
