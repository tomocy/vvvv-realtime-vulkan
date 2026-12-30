#pragma once

#include <cassert>
#include <concepts>
#include <format>
#include <functional>
#include <type_traits>
#include <utility>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "vk_result.h" // IWYU pragma: keep
#include "vk_struct.h"

namespace vvvv {
template <typename R>
    requires std::invocable<const R&, VkCommandBuffer>
    && std::same_as<std::invoke_result_t<const R&, VkCommandBuffer>, void>
struct RecordToVkCommandBuffer {
public:
    explicit RecordToVkCommandBuffer(VkCommandBuffer commandBuffer, R record) noexcept
        : commandBuffer(commandBuffer)
        , record(std::move(record))
    {
    }

public:
    [[nodiscard]] Error operator()() const noexcept(std::is_nothrow_invocable_v<const R&, VkCommandBuffer>)
    {
        {
            const auto err = vkBeginCommandBuffer(commandBuffer, &beginInfo);
            if (err != VK_SUCCESS) {
                return Error(std::format("{}", err));
            }
        }

        std::invoke(record, commandBuffer);

        {
            const auto err = vkEndCommandBuffer(commandBuffer);
            if (err != VK_SUCCESS) {
                return Error(std::format("{}", err));
            }
        }

        return Error::none();
    }

public:
    template <typename F>
        requires std::invocable<F&, RecordToVkCommandBuffer&>
        && std::same_as<std::invoke_result_t<F&, RecordToVkCommandBuffer&>, void>
    RecordToVkCommandBuffer& with(F&& options) noexcept(std::is_nothrow_invocable_v<F&, RecordToVkCommandBuffer&>)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkCommandBuffer commandBuffer = VK_NULL_HANDLE;
    VkCommandBufferBeginInfo beginInfo = vkStruct<VkCommandBufferBeginInfo>();
    R record;
};
} // namespace vvvv

namespace vvvv {
struct ResetVkCommandBuffer {
public:
    explicit ResetVkCommandBuffer(VkCommandBuffer commandBuffer) noexcept
        : commandBuffer(commandBuffer)
    {
    }

public:
    [[nodiscard]] Error operator()() const noexcept
    {
        const auto err = vkResetCommandBuffer(commandBuffer, 0);
        if (err != VK_SUCCESS) {
            return Error(std::format("{}", err));
        }

        return Error::none();
    }

public:
    template <typename F>
        requires std::invocable<F&, ResetVkCommandBuffer&>
        && std::same_as<std::invoke_result_t<F&, ResetVkCommandBuffer&>, void>
    ResetVkCommandBuffer& with(F&& options) noexcept(std::is_nothrow_invocable_v<F&, ResetVkCommandBuffer&>)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkCommandBuffer commandBuffer = VK_NULL_HANDLE;
    VkCommandBufferResetFlags flags = 0;
};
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
