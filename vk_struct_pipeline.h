#pragma once

#include <cstdint>
#include <span>
#include <vulkan/vulkan_core.h>

#include "vk_struct_core.h"

namespace vvvv {
template <>
struct VkStructOptions<VkPipelineLayoutCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineLayoutCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPipelineRenderingCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineRenderingCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO; };
    }

    static constexpr auto colorAttachmentFormats(std::span<const VkFormat> formats) noexcept
    {
        return [formats](VkPipelineRenderingCreateInfo& v) constexpr {
            v.colorAttachmentCount = static_cast<uint32_t>(formats.size());
            v.pColorAttachmentFormats = formats.data();
        };
    }
};

template <>
struct VkStructOptions<VkGraphicsPipelineCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkGraphicsPipelineCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO; };
    }

    static constexpr auto stages(std::span<const VkPipelineShaderStageCreateInfo> stages) noexcept
    {
        return [stages](VkGraphicsPipelineCreateInfo& v) constexpr {
            v.stageCount = static_cast<uint32_t>(stages.size());
            v.pStages = stages.data();
        };
    }
};

template <>
struct VkStructOptions<VkPipelineShaderStageCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineShaderStageCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPipelineVertexInputStateCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineVertexInputStateCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPipelineInputAssemblyStateCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineInputAssemblyStateCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPipelineViewportStateCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineViewportStateCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPipelineRasterizationStateCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineRasterizationStateCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO; };
    }

    static constexpr auto plain() noexcept
    {
        return [](VkPipelineRasterizationStateCreateInfo& v) constexpr {
            v.lineWidth = 1.0F;
        };
    }
};

template <>
struct VkStructOptions<VkPipelineMultisampleStateCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineMultisampleStateCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO; };
    }

    static constexpr auto plain() noexcept
    {
        return [](VkPipelineMultisampleStateCreateInfo& v) constexpr {
            v.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        };
    }
};

template <>
struct VkStructOptions<VkPipelineColorBlendStateCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineColorBlendStateCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO; };
    }

    static constexpr auto attachments(std::span<const VkPipelineColorBlendAttachmentState> attachments) noexcept
    {
        return [attachments](VkPipelineColorBlendStateCreateInfo& v) constexpr {
            v.attachmentCount = static_cast<uint32_t>(attachments.size());
            v.pAttachments = attachments.data();
        };
    }
};

template <>
struct VkStructOptions<VkPipelineDynamicStateCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineDynamicStateCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO; };
    }

    static constexpr auto dynamicStates(std::span<const VkDynamicState> states) noexcept
    {
        return [states](VkPipelineDynamicStateCreateInfo& v) constexpr {
            v.dynamicStateCount = static_cast<uint32_t>(states.size());
            v.pDynamicStates = states.data();
        };
    }
};
} // namespace vvvv
