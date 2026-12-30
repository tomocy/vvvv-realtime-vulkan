#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <functional>
#include <type_traits>
#include <utility>
#include <vulkan/vulkan_core.h>

namespace vvvv {
template <typename T>
struct VkStructOptions;

template <typename T>
concept VkStructConcept = requires(T v) {
    { v.sType } -> std::same_as<VkStructureType&>;
} && requires(T& v) {
    { std::invoke(VkStructOptions<T>::sType(), v) } -> std::same_as<void>;
};

template <typename T, typename F = decltype([](T&) constexpr {})>
    requires VkStructConcept<T>
    && std::invocable<F&, T&>
    && std::same_as<std::invoke_result_t<F&, T&>, void>
constexpr T vkStruct(F&& f = {}) noexcept(std::is_nothrow_invocable_v<F&, T&>)
{
    T v {};
    std::invoke(VkStructOptions<T>::sType(), v);
    std::invoke(std::forward<F>(f), v);
    return v;
}
} // namespace vvvv

namespace vvvv {
template <>
struct VkStructOptions<VkApplicationInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkApplicationInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO; };
    }
};

template <>
struct VkStructOptions<VkInstanceCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkInstanceCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkDebugUtilsMessengerCreateInfoEXT> {
    static constexpr auto sType() noexcept
    {
        return [](VkDebugUtilsMessengerCreateInfoEXT& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT; };
    }
};

template <>
struct VkStructOptions<VkQueueFamilyProperties2> {
    static constexpr auto sType() noexcept
    {
        return [](VkQueueFamilyProperties2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2; };
    }
};

template <>
struct VkStructOptions<VkPhysicalDeviceVulkan11Features> {
    static constexpr auto sType() noexcept
    {
        return [](VkPhysicalDeviceVulkan11Features& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES; };
    }
};

template <>
struct VkStructOptions<VkPhysicalDeviceVulkan13Features> {
    static constexpr auto sType() noexcept
    {
        return [](VkPhysicalDeviceVulkan13Features& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES; };
    }
};

template <>
struct VkStructOptions<VkDeviceCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkDeviceCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkDeviceQueueCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkDeviceQueueCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkBufferCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkBufferCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkImageCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkImageCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPhysicalDeviceMemoryProperties2> {
    static constexpr auto sType() noexcept
    {
        return [](VkPhysicalDeviceMemoryProperties2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PROPERTIES_2; };
    }
};

template <>
struct VkStructOptions<VkMemoryRequirements2> {
    static constexpr auto sType() noexcept
    {
        return [](VkMemoryRequirements2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2; };
    }
};

template <>
struct VkStructOptions<VkBufferMemoryRequirementsInfo2> {
    static constexpr auto sType() noexcept
    {
        return [](VkBufferMemoryRequirementsInfo2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_REQUIREMENTS_INFO_2; };
    }
};

template <>
struct VkStructOptions<VkImageMemoryRequirementsInfo2> {
    static constexpr auto sType() noexcept
    {
        return [](VkImageMemoryRequirementsInfo2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2; };
    }
};

template <>
struct VkStructOptions<VkMemoryAllocateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkMemoryAllocateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkBindBufferMemoryInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkBindBufferMemoryInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BIND_BUFFER_MEMORY_INFO; };
    }
};

template <>
struct VkStructOptions<VkBindImageMemoryInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkBindImageMemoryInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO; };
    }
};

template <>
struct VkStructOptions<VkImageViewCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkImageViewCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkCommandPoolCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkCommandPoolCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkCommandBufferAllocateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkCommandBufferAllocateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkCommandBufferBeginInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkCommandBufferBeginInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO; };
    }
};

template <>
struct VkStructOptions<VkFenceCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkFenceCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkSubmitInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkSubmitInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO; };
    }
};

template <>
struct VkStructOptions<VkShaderModuleCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkShaderModuleCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPipelineLayoutCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineLayoutCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO; };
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
};

template <>
struct VkStructOptions<VkPipelineMultisampleStateCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineMultisampleStateCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPipelineColorBlendStateCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineColorBlendStateCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkPipelineDynamicStateCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkPipelineDynamicStateCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkGraphicsPipelineCreateInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkGraphicsPipelineCreateInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO; };
    }
};

template <>
struct VkStructOptions<VkBufferMemoryBarrier2> {
    static constexpr auto sType() noexcept
    {
        return [](VkBufferMemoryBarrier2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2; };
    }
};

template <>
struct VkStructOptions<VkImageMemoryBarrier2> {
    static constexpr auto sType() noexcept
    {
        return [](VkImageMemoryBarrier2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2; };
    }
};

template <>
struct VkStructOptions<VkDependencyInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkDependencyInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO; };
    }
};

template <>
struct VkStructOptions<VkRenderingInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkRenderingInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_RENDERING_INFO; };
    }
};

template <>
struct VkStructOptions<VkRenderingAttachmentInfo> {
    static constexpr auto sType() noexcept
    {
        return [](VkRenderingAttachmentInfo& v) constexpr { v.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO; };
    }
};

template <>
struct VkStructOptions<VkBufferImageCopy2> {
    static constexpr auto sType() noexcept
    {
        return [](VkBufferImageCopy2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2; };
    }
};

template <>
struct VkStructOptions<VkCopyImageToBufferInfo2> {
    static constexpr auto sType() noexcept
    {
        return [](VkCopyImageToBufferInfo2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_COPY_IMAGE_TO_BUFFER_INFO_2; };
    }
};
} // namespace vvvv

namespace vvvv {
template <typename T>
concept VkBaseOutStructureConcept = requires(T v) {
    { v.sType } -> std::same_as<VkStructureType&>;
    { v.pNext } -> std::same_as<void*&>;
};
} // namespace vvvv

namespace vvvv {
struct ChainVkBaseOutStructures {
public:
    template <VkBaseOutStructureConcept... Ts>
    constexpr void* operator()(Ts&... vs) const noexcept
    {
        static_assert(sizeof...(vs) > 0);

        auto structs = std::to_array<VkBaseOutStructure*>({
            reinterpret_cast<VkBaseOutStructure*>(&vs)..., // NOLINT(cppcoreguidelines-pro-type-reinterpret-cast
        });
        for (size_t i = 0; i < structs.size() - 1; ++i) {
            structs[i]->pNext = structs[i + 1];
        }
        structs.back()->pNext = nullptr;

        return structs.front();
    }
};
} // namespace vvvv
