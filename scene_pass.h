#pragma once

#include <array>
#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "result.h"
#include "scoped.h"
#include "vk_command.h"
#include "vk_graphics.h"
#include "vk_image.h"
#include "vk_struct.h"

namespace vvvv {
struct ScenePass {
public:
    ScenePass() = default;

    ScenePass(
        Scoped<VkImageView> outputImageView,
        VkGraphicsKernel triangleKernel
    )
        : outputImageView_(std::move(outputImageView))
        , triangleKernel_(std::move(triangleKernel))
    {
    }

public:
    void record(VkCommandBuffer commandBuffer) const noexcept
    {
        const auto renderExtent = VkExtent2D { .width = 512, .height = 512 };

        const auto colorAttachments = std::to_array({
            vkStructZero<VkRenderingAttachmentInfo>([&](auto& v) {
                v.imageView = outputImageView_.value();
                v.imageLayout = VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL;
                v.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
                v.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
            }),
        });

        VkDynamicRendering([&](auto commandBuffer) {
            triangleKernel_.draw(commandBuffer, 3);
        })
            .with([&](auto& opts) {
                opts.info.renderArea.extent = renderExtent;
                opts.info.colorAttachmentCount = colorAttachments.size();
                opts.info.pColorAttachments = colorAttachments.data();
                opts.viewport.width = renderExtent.width;
                opts.viewport.height = renderExtent.height;
                opts.scissor.extent = renderExtent;
            })
            .record(commandBuffer);
    }

private:
    Scoped<VkImageView> outputImageView_;

    VkGraphicsKernel triangleKernel_;
};
} // namespace vvvv

namespace vvvv {
struct CreateScenePass {
public:
    Result::Either<ScenePass, Error> operator()() const noexcept
    {
        Scoped<VkImageView> outputImageView {};
        {
            auto r = CreateVkImageView(device)
                         .with([&](auto& opts) {
                             opts.info.image = outputImage;
                             opts.info.viewType = VK_IMAGE_VIEW_TYPE_2D;
                             opts.info.format = VK_FORMAT_B8G8R8A8_UNORM;
                             opts.info.components = VkComponentMapping {
                                 .r = VK_COMPONENT_SWIZZLE_IDENTITY,
                                 .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                                 .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                                 .a = VK_COMPONENT_SWIZZLE_IDENTITY,
                             };
                             opts.info.subresourceRange = VkImageSubresourceRange {
                                 .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                                 .baseMipLevel = 0,
                                 .levelCount = 1,
                                 .baseArrayLayer = 0,
                                 .layerCount = 1,
                             };
                             opts.allocator = allocator;
                         })();
            if (!r.isOK()) {
                return Result::Error(Error::wrap("creating VkImageView for output image", r.error()));
            }

            outputImageView = std::move(r.ok());
        }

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

        return Result::OK(
            ScenePass(
                std::move(outputImageView),
                std::move(triangleKernel)
            )
        );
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
    VkImage outputImage = VK_NULL_HANDLE;
    VkAllocationCallbacks* allocator = nullptr;
};
} // namespace vvvv
