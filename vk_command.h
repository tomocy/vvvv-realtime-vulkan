#pragma once

#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "vk_result.h"
#include "vk_struct.h"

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
template <typename R = decltype([](VkCommandBuffer) constexpr {})>
    requires std::invocable<const R&, VkCommandBuffer>
    && std::same_as<std::invoke_result_t<const R&, VkCommandBuffer>, void>
struct VkDynamicRendering {
public:
    explicit VkDynamicRendering(R f) noexcept
        : f(std::move(f))
    {
    }

public:
    void record(VkCommandBuffer commandBuffer) const noexcept(std::is_nothrow_invocable_v<const R&, VkCommandBuffer>)
    {
        vkCmdBeginRendering(commandBuffer, &info);

        vkCmdSetViewport(commandBuffer, 0, 1, &viewport);
        vkCmdSetScissor(commandBuffer, 0, 1, &scissor);

        std::invoke(f, commandBuffer);

        vkCmdEndRendering(commandBuffer);
    }

public:
    template <typename F>
        requires std::invocable<F&, VkDynamicRendering&>
        && std::same_as<std::invoke_result_t<F&, VkDynamicRendering&>, void>
    VkDynamicRendering& with(F&& options)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkRenderingInfo info = vkStruct<VkRenderingInfo>([](auto& v) {
        v.layerCount = 1;
    });

    VkViewport viewport = {};
    VkRect2D scissor = {};

    R f;
};
} // namespace vvvv
