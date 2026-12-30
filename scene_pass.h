#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <functional>
#include <type_traits>
#include <utility>
#include <vector>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "file.h"
#include "graphics_kernel.h"
#include "result.h"
#include "scoped.h"
#include "vk_command.h"
#include "vk_result.h"
#include "vk_struct.h"

namespace vvvv {
struct ScenePass {
public:
    ScenePass() = default;

    ScenePass(
        Scoped<VkImageView> outputImageView,
        GraphicsKernel triangleKernel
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
            vkStruct<VkRenderingAttachmentInfo>([&](auto& v) {
                v.imageView = outputImageView_.value();
                v.imageLayout = VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL;
                v.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
                v.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
            }),
        });

        const auto info = vkStruct<VkRenderingInfo>(
            VkStructOptions<VkRenderingInfo>::plain(),
            VkStructOptions<VkRenderingInfo>::colorAttachments(colorAttachments),
            [&](auto& v) {
                v.renderArea.extent = renderExtent;
            }
        );

        withVkRendering(commandBuffer, info, [&](VkCommandBuffer commandBuffer) {
            const auto viewports = std::to_array({
                VkViewport {
                    .width = static_cast<float>(renderExtent.width),
                    .height = static_cast<float>(renderExtent.height),
                },
            });
            vkCmdSetViewport(commandBuffer, 0, viewports.size(), viewports.data());

            const auto scissors = std::to_array({
                VkRect2D { .extent = renderExtent },
            });
            vkCmdSetScissor(commandBuffer, 0, scissors.size(), scissors.data());

            triangleKernel_.draw(commandBuffer, 3);
        });
    }

private:
    Scoped<VkImageView> outputImageView_;

    GraphicsKernel triangleKernel_;
};
} // namespace vvvv

namespace vvvv {
struct CreateScenePass {
public:
    Result::Either<ScenePass, Error> operator()() const noexcept
    {
        Scoped<VkImageView> outputImageView {};
        {
            const auto info = vkStruct<VkImageViewCreateInfo>(
                VkStructOptions<VkImageViewCreateInfo>::plain(),
                [&](auto& v) {
                    v.image = outputImage;
                    v.viewType = VK_IMAGE_VIEW_TYPE_2D;
                    v.format = VK_FORMAT_B8G8R8A8_UNORM;
                    v.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
                }
            );

            VkImageView h = VK_NULL_HANDLE;
            const auto r = vkCreateImageView(device, &info, allocator, &h);
            if (r != VK_SUCCESS) {
                return Result::Error(Error::wrap("creating VkImageView for output image", vkResultError(r)));
            }

            outputImageView = Scoped(h, { .device = device, .allocator = allocator });
        }

        GraphicsKernel triangleKernel {};
        {
            std::vector<std::byte> vertexShaderCode {};
            {
                auto r = FileReader().read("build/shader/triangle.vertex.spv");
                if (!r.isOK()) {
                    return Result::Error(Error::wrap("reading vertex shader file for triangle", r.error()));
                }

                vertexShaderCode = std::move(r.ok());
            }

            std::vector<std::byte> fragmentShaderCode {};
            {
                auto r = FileReader().read("build/shader/triangle.fragment.spv");
                if (!r.isOK()) {
                    return Result::Error(Error::wrap("reading fragment shader file for triangle", r.error()));
                }

                fragmentShaderCode = std::move(r.ok());
            }

            const auto dynamicState = std::to_array({
                VK_DYNAMIC_STATE_VIEWPORT,
                VK_DYNAMIC_STATE_SCISSOR,
            });

            const auto colorBlendAttachments = std::to_array({
                VkPipelineColorBlendAttachmentState {
                    .colorWriteMask = static_cast<VkFlags>(0)
                        | VK_COLOR_COMPONENT_R_BIT
                        | VK_COLOR_COMPONENT_G_BIT
                        | VK_COLOR_COMPONENT_B_BIT
                        | VK_COLOR_COMPONENT_A_BIT,
                },
            });

            const auto colorAttachmentFormats = std::to_array({
                VK_FORMAT_B8G8R8A8_UNORM,
            });

            auto r = CreateGraphicsKernel(device).with([&](auto& opts) {
                opts.vertexShaderCode = vertexShaderCode;
                opts.fragmentShaderCode = fragmentShaderCode;
                opts.viewportState.viewportCount = 1;
                opts.viewportState.scissorCount = 1;
                opts.dynamicState = vkStruct<VkPipelineDynamicStateCreateInfo>(
                    VkStructOptions<VkPipelineDynamicStateCreateInfo>::dynamicStates(dynamicState)
                );
                opts.colorBlendState = vkStruct<VkPipelineColorBlendStateCreateInfo>(
                    VkStructOptions<VkPipelineColorBlendStateCreateInfo>::attachments(colorBlendAttachments)
                );
                opts.renderingInfo = vkStruct<VkPipelineRenderingCreateInfo>(
                    VkStructOptions<VkPipelineRenderingCreateInfo>::colorAttachmentFormats(colorAttachmentFormats)
                );
                opts.allocator = allocator;
            })();
            if (!r.isOK()) {
                return Result::Error(Error::wrap("creating GraphicsKernel for triangle", r.error()));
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
