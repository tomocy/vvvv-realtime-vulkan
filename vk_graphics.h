#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <type_traits>
#include <utility>
#include <vector>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "file.h"
#include "result.h"
#include "scoped.h"
#include "vk_result.h"
#include "vk_struct.h"

namespace vvvv {
struct VkGraphicsKernel {
public:
    VkGraphicsKernel() = default;

    VkGraphicsKernel(Scoped<VkPipelineLayout> pipelineLayout, Scoped<VkPipeline> pipeline)
        : pipelineLayout_(std::move(pipelineLayout))
        , pipeline_(std::move(pipeline))
    {
    }

public:
    void draw(
        VkCommandBuffer commandBuffer,
        const uint32_t vertexCount,
        const uint32_t instanceCount = 1,
        const uint32_t firstVertex = 0,
        const uint32_t firstInstance = 0
    ) const noexcept
    {
        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_.value());
        vkCmdDraw(commandBuffer, vertexCount, instanceCount, firstVertex, firstInstance);
    }

private:
    Scoped<VkPipelineLayout> pipelineLayout_;
    Scoped<VkPipeline> pipeline_;
};
} // namespace vvvv

namespace vvvv {
struct CreateVkGraphicsKernel {
public:
    explicit CreateVkGraphicsKernel(VkDevice device)
        : device(device)
    {
    }

public:
    Result::Either<VkGraphicsKernel, Error> operator()() const
    {
        Scoped<VkPipelineLayout> pipelineLayout {};
        {
            const auto info = vkStruct<VkPipelineLayoutCreateInfo>();

            VkPipelineLayout h = VK_NULL_HANDLE;
            const auto r = vkCreatePipelineLayout(device, &info, allocator, &h);
            if (r != VK_SUCCESS) {
                return Result::Error(Error::wrap("creating VkPipelineLayout", vkResultError(r)));
            }

            pipelineLayout = Scoped(h, { .device = device, .allocator = allocator });
        }

        Scoped<VkShaderModule> vertexShaderModule {};
        {
            std::vector<std::byte> code {};
            {
                auto r = FileReader().read(vertexShaderFilepath);
                if (!r.isOK()) {
                    return Result::Error(Error::wrap("reading vertex shader file", r.error()));
                }

                code = std::move(r.ok());
            }

            const auto info = vkStruct<VkShaderModuleCreateInfo>(
                VkStructOptions<VkShaderModuleCreateInfo>::code(code)
            );

            VkShaderModule h = VK_NULL_HANDLE;
            const auto r = vkCreateShaderModule(device, &info, allocator, &h);
            if (r != VK_SUCCESS) {
                return Result::Error(Error::wrap("creating vertex VkShaderModule", vkResultError(r)));
            }

            vertexShaderModule = Scoped(h, { .device = device, .allocator = allocator });
        }

        Scoped<VkShaderModule> fragmentShaderModule {};
        {
            std::vector<std::byte> code {};
            {
                auto r = FileReader().read(fragmentShaderFilepath);
                if (!r.isOK()) {
                    return Result::Error(Error::wrap("reading fragment shader file", r.error()));
                }

                code = std::move(r.ok());
            }

            const auto info = vkStruct<VkShaderModuleCreateInfo>(
                VkStructOptions<VkShaderModuleCreateInfo>::code(code)
            );

            VkShaderModule h = VK_NULL_HANDLE;
            const auto r = vkCreateShaderModule(device, &info, allocator, &h);
            if (r != VK_SUCCESS) {
                return Result::Error(Error::wrap("creating fragment VkShaderModule", vkResultError(r)));
            }

            fragmentShaderModule = Scoped(h, { .device = device, .allocator = allocator });
        }

        Scoped<VkPipeline> pipeline {};
        {
            const auto stages = std::to_array({
                vkStruct<VkPipelineShaderStageCreateInfo>([&](auto& v) {
                    v.stage = VK_SHADER_STAGE_VERTEX_BIT;
                    v.module = vertexShaderModule.value();
                    v.pName = vertexShaderEntryPoint;
                }),
                vkStruct<VkPipelineShaderStageCreateInfo>([&](auto& v) {
                    v.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
                    v.module = fragmentShaderModule.value();
                    v.pName = fragmentShaderEntryPoint;
                }),
            });

            const auto info = vkStruct<VkGraphicsPipelineCreateInfo>([&](auto& v) {
                v.pNext = &renderingInfo;
                v.layout = pipelineLayout.value();
                v.stageCount = static_cast<uint32_t>(stages.size());
                v.pStages = stages.data();
                v.pVertexInputState = &vertexInputState;
                v.pInputAssemblyState = &inputAssemblyState;
                v.pViewportState = &viewportState;
                v.pRasterizationState = &rasterizationState;
                v.pMultisampleState = &multisampleState;
                v.pColorBlendState = &colorBlendState;
                v.pDynamicState = &dynamicState;
            });

            VkPipeline h = VK_NULL_HANDLE;
            const auto r = vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &info, allocator, &h);
            if (r != VK_SUCCESS) {
                return Result::Error(Error::wrap("creating VkGraphicsPipeline", vkResultError(r)));
            }

            pipeline = Scoped(h, { .device = device, .allocator = allocator });
        }

        return Result::OK(
            VkGraphicsKernel(
                std::move(pipelineLayout),
                std::move(pipeline)
            )
        );
    }

public:
    template <typename F>
        requires std::invocable<F&, CreateVkGraphicsKernel&>
        && std::same_as<std::invoke_result_t<F&, CreateVkGraphicsKernel&>, void>
    CreateVkGraphicsKernel& with(F&& f) noexcept(std::is_nothrow_invocable_v<F&, CreateVkGraphicsKernel&>)
    {
        std::invoke(std::forward<F>(f), *this);
        return *this;
    }

public:
    VkDevice device = VK_NULL_HANDLE;

    std::filesystem::path vertexShaderFilepath;
    const char* vertexShaderEntryPoint = "main";

    std::filesystem::path fragmentShaderFilepath;
    const char* fragmentShaderEntryPoint = "main";

    VkPipelineVertexInputStateCreateInfo vertexInputState = vkStruct<VkPipelineVertexInputStateCreateInfo>();

    VkPipelineInputAssemblyStateCreateInfo inputAssemblyState = vkStruct<VkPipelineInputAssemblyStateCreateInfo>([](auto& v) {
        v.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    });

    VkPipelineViewportStateCreateInfo viewportState = vkStruct<VkPipelineViewportStateCreateInfo>();

    VkPipelineRasterizationStateCreateInfo rasterizationState = vkStruct<VkPipelineRasterizationStateCreateInfo>(
        VkStructOptions<VkPipelineRasterizationStateCreateInfo>::plain()
    );

    VkPipelineMultisampleStateCreateInfo multisampleState = vkStruct<VkPipelineMultisampleStateCreateInfo>(
        VkStructOptions<VkPipelineMultisampleStateCreateInfo>::plain()
    );

    VkPipelineColorBlendStateCreateInfo colorBlendState = vkStruct<VkPipelineColorBlendStateCreateInfo>();
    VkPipelineDynamicStateCreateInfo dynamicState = vkStruct<VkPipelineDynamicStateCreateInfo>();

    VkPipelineRenderingCreateInfo renderingInfo = vkStruct<VkPipelineRenderingCreateInfo>();

    VkAllocationCallbacks* allocator = nullptr;
};
} // namespace vvvv
