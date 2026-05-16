#pragma once

#include <array>
#include <functional>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "result.h"
#include "vk_command.h"
#include "vk_graphics.h"

namespace vvvv {
struct ScenePass {
public:
    ScenePass() = default;

    explicit ScenePass(VkGraphicsKernel triangleKernel)
        : triangleKernel_(std::move(triangleKernel))
    {
    }

public:
    void record(VkCommandBuffer commandBuffer) const noexcept
    {
        const auto renderExtent = VkExtent2D { .width = 512, .height = 512 };

        VkDynamicRendering([&](auto commandBuffer) {
            triangleKernel_.draw(commandBuffer, 3);
        })
            .with([&](auto& opts) {
                opts.info.renderArea.extent = renderExtent;
                opts.viewport.width = renderExtent.width;
                opts.viewport.height = renderExtent.height;
                opts.scissor.extent = renderExtent;
            })
            .record(commandBuffer);
    }

private:
    VkGraphicsKernel triangleKernel_;
};
} // namespace vvvv

namespace vvvv {
struct CreateScenePass {
public:
    Result::Either<ScenePass, Error> operator()() const noexcept
    {
        VkGraphicsKernel triangleKernel {};
        {
            const auto dynamicState = std::to_array({
                VK_DYNAMIC_STATE_VIEWPORT,
                VK_DYNAMIC_STATE_SCISSOR,
            });

            auto r = CreateVkGraphicsKernel(device).with([&](auto& opts) {
                opts.vertexShaderFilepath = "build/shader/triangle.vertex.spv";
                opts.fragmentShaderFilepath = "build/shader/triangle.fragment.spv";
                opts.viewportState.viewportCount = 1;
                opts.viewportState.scissorCount = 1;
                opts.dynamicState.dynamicStateCount = dynamicState.size();
                opts.dynamicState.pDynamicStates = dynamicState.data();
                opts.allocator = allocator;
            })();
            if (!r.isOK()) {
                return Result::Error(Error::wrap("creating VkGraphicsKernel for triangle", r.error()));
            }

            triangleKernel = std::move(r.ok());
        }

        return Result::OK(ScenePass(std::move(triangleKernel)));
    }

public:
    template <typename F>
        requires std::invocable<F&, CreateScenePass&>
        && std::same_as<std::invoke_result_t<F&, CreateScenePass&>, void>
    CreateScenePass& with(F&& options) noexcept
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkDevice device = VK_NULL_HANDLE;
    VkAllocationCallbacks* allocator = nullptr;
};
} // namespace vvvv
