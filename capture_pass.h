#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <format>
#include <functional>
#include <span>
#include <type_traits>
#include <utility>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "result.h"
#include "scoped.h"
#include "vk_memory.h"
#include "vk_result.h"
#include "vk_struct.h"

namespace vvvv {
struct CapturePass {
public:
    CapturePass() = default;

    CapturePass(
        VkImage image,
        VkImageLayout imageLayout,
        VkExtent2D extent,
        uint32_t bytesPerPixel,
        Scoped<OnVkDeviceMemory<VkBuffer>> stagingBuffer,
        Scoped<MappedVkDeviceMemory> stagingPixels
    )
        : image_(image)
        , imageLayout_(imageLayout)
        , extent_(extent)
        , bytesPerPixel_(bytesPerPixel)
        , stagingBuffer_(std::move(stagingBuffer))
        , stagingPixels_(std::move(stagingPixels))
    {
    }

public:
    void record(
        VkCommandBuffer commandBuffer,
        const VkPipelineStageFlags2 srcStageMask,
        const VkAccessFlags2 srcAccessMask,
        const VkPipelineStageFlags2 dstStageMask,
        const VkAccessFlags2 dstAccessMask
    ) const noexcept
    {
        constexpr auto subresourceRange = VkImageSubresourceRange {
            .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
            .levelCount = 1,
            .layerCount = 1,
        };

        {
            const auto barriers = std::to_array({
                vkStruct<VkImageMemoryBarrier2>([&](auto& v) {
                    v.srcStageMask = srcStageMask;
                    v.srcAccessMask = srcAccessMask;
                    v.dstStageMask = VK_PIPELINE_STAGE_2_COPY_BIT;
                    v.dstAccessMask = VK_ACCESS_2_TRANSFER_READ_BIT;
                    v.oldLayout = imageLayout_;
                    v.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
                    v.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                    v.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                    v.image = image_;
                    v.subresourceRange = subresourceRange;
                }),
            });

            const auto info = vkStruct<VkDependencyInfo>([&](auto& v) {
                v.imageMemoryBarrierCount = barriers.size();
                v.pImageMemoryBarriers = barriers.data();
            });

            vkCmdPipelineBarrier2(commandBuffer, &info);
        }
        {
            const auto regions = std::to_array({
                vkStruct<VkBufferImageCopy2>([&](auto& v) {
                    v.imageSubresource = VkImageSubresourceLayers {
                        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                        .layerCount = 1,
                    };
                    v.imageExtent = VkExtent3D { .width = extent_.width, .height = extent_.height, .depth = 1 };
                }),
            });

            const auto info = vkStruct<VkCopyImageToBufferInfo2>([&](auto& v) {
                v.srcImage = image_;
                v.srcImageLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
                v.dstBuffer = stagingBuffer_.value().value;
                v.regionCount = regions.size();
                v.pRegions = regions.data();
            });

            vkCmdCopyImageToBuffer2(commandBuffer, &info);
        }
        {
            const auto bufferBarriers = std::to_array({
                vkStruct<VkBufferMemoryBarrier2>([&](auto& v) {
                    v.srcStageMask = VK_PIPELINE_STAGE_2_COPY_BIT;
                    v.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
                    v.dstStageMask = VK_PIPELINE_STAGE_2_HOST_BIT;
                    v.dstAccessMask = VK_ACCESS_2_HOST_READ_BIT;
                    v.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                    v.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                    v.buffer = stagingBuffer_.value().value;
                    v.offset = 0;
                    v.size = VK_WHOLE_SIZE;
                }),
            });

            const auto imageBarriers = std::to_array({
                vkStruct<VkImageMemoryBarrier2>([&](auto& v) {
                    v.srcStageMask = VK_PIPELINE_STAGE_2_COPY_BIT;
                    v.srcAccessMask = VK_ACCESS_2_NONE;
                    v.dstStageMask = dstStageMask;
                    v.dstAccessMask = dstAccessMask;
                    v.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
                    v.newLayout = imageLayout_;
                    v.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                    v.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                    v.image = image_;
                    v.subresourceRange = subresourceRange;
                }),
            });

            const auto info = vkStruct<VkDependencyInfo>([&](auto& v) {
                v.bufferMemoryBarrierCount = bufferBarriers.size();
                v.pBufferMemoryBarriers = bufferBarriers.data();
                v.imageMemoryBarrierCount = imageBarriers.size();
                v.pImageMemoryBarriers = imageBarriers.data();
            });

            vkCmdPipelineBarrier2(commandBuffer, &info);
        }
    }

    [[nodiscard]] std::span<const std::byte> pixels() const noexcept
    {
        return {
            static_cast<const std::byte*>(stagingPixels_.value().data),
            static_cast<size_t>(extent_.width) * extent_.height * bytesPerPixel_,
        };
    }

private:
    VkImage image_ = VK_NULL_HANDLE;
    VkImageLayout imageLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
    VkExtent2D extent_ = {};
    uint32_t bytesPerPixel_ = 0;

    Scoped<OnVkDeviceMemory<VkBuffer>> stagingBuffer_;
    Scoped<MappedVkDeviceMemory> stagingPixels_;
};
} // namespace vvvv

namespace vvvv {
struct CreateCapturePass {
public:
    Result::Either<CapturePass, Error> operator()() const noexcept
    {
        Scoped<OnVkDeviceMemory<VkBuffer>> stagingBuffer {};
        {
            Scoped<VkBuffer> buffer {};
            {
                const auto info = vkStruct<VkBufferCreateInfo>([&](auto& v) {
                    v.size = static_cast<VkDeviceSize>(extent.width) * extent.height * bytesPerPixel;
                    v.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
                });

                VkBuffer h = VK_NULL_HANDLE;
                const auto r = vkCreateBuffer(device, &info, allocator, &h);
                if (r != VK_SUCCESS) {
                    return Result::Error(Error::wrap("creating VkBuffer for staging buffer", vkResultError(r)));
                }

                buffer = Scoped(h, { .device = device, .allocator = allocator });
            }

            Scoped<VkDeviceMemory> memory {};
            {
                auto reqs = vkStruct<VkMemoryRequirements2>();
                const auto info = vkStruct<VkBufferMemoryRequirementsInfo2>([&](auto& v) {
                    v.buffer = buffer.value();
                });
                vkGetBufferMemoryRequirements2(device, &info, &reqs);

                uint32_t typeIndex = 0;
                {
                    const auto typeBits = reqs.memoryRequirements.memoryTypeBits;
                    const auto propFlags = static_cast<VkMemoryPropertyFlags>(0)
                        | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT
                        | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
                    const auto r = findVkMemoryTypeIndex(memoryProperties, typeBits, propFlags);
                    if (!r.has_value()) {
                        return Result::Error(Error::wrap(
                            "finding VkDeviceMemory type index for staging buffer",
                            Error(std::format("no suitable type (typeBits: {}, propFlags: {})", typeBits, propFlags))
                        ));
                    }

                    typeIndex = *r;
                }

                {
                    const auto info = vkStruct<VkMemoryAllocateInfo>([&](auto& v) {
                        v.allocationSize = reqs.memoryRequirements.size;
                        v.memoryTypeIndex = typeIndex;
                    });

                    VkDeviceMemory h = VK_NULL_HANDLE;
                    const auto r = vkAllocateMemory(device, &info, allocator, &h);
                    if (r != VK_SUCCESS) {
                        return Result::Error(Error::wrap("allocating VkDeviceMemory for staging buffer", vkResultError(r)));
                    }

                    memory = Scoped(h, { .device = device, .allocator = allocator });
                }
            }
            {
                const auto infos = std::to_array({
                    vkStruct<VkBindBufferMemoryInfo>([&](auto& v) {
                        v.buffer = buffer.value();
                        v.memory = memory.value();
                    }),
                });

                const auto r = vkBindBufferMemory2(device, infos.size(), infos.data());
                if (r != VK_SUCCESS) {
                    return Result::Error(Error::wrap("binding VkBuffer memory for staging buffer", vkResultError(r)));
                }
            }

            stagingBuffer = Scoped(
                OnVkDeviceMemory(buffer.release(), memory.release()),
                {
                    .value = {
                        .device = device,
                        .allocator = allocator,
                    },
                    .memory = {
                        .device = device,
                        .allocator = allocator,
                    },
                }
            );
        }

        Scoped<MappedVkDeviceMemory> stagingPixels {};
        {
            void* h = nullptr;
            const auto r = vkMapMemory(device, stagingBuffer.value().memory, 0, VK_WHOLE_SIZE, 0, &h);
            if (r != VK_SUCCESS) {
                return Result::Error(Error::wrap("mapping VkDeviceMemory for staging buffer", vkResultError(r)));
            }

            stagingPixels = Scoped(MappedVkDeviceMemory { .data = h }, { .device = device, .memory = stagingBuffer.value().memory });
        }

        return Result::OK(
            CapturePass(
                image,
                imageLayout,
                extent,
                bytesPerPixel,
                std::move(stagingBuffer),
                std::move(stagingPixels)
            )
        );
    }

public:
    template <typename F>
        requires std::invocable<F&, CreateCapturePass&>
        && std::same_as<std::invoke_result_t<F&, CreateCapturePass&>, void>
    CreateCapturePass& with(F&& options) noexcept(std::is_nothrow_invocable_v<F&, CreateCapturePass&>)
    {
        std::invoke(std::forward<F>(options), *this);
        return *this;
    }

public:
    VkPhysicalDeviceMemoryProperties memoryProperties {};
    VkDevice device = VK_NULL_HANDLE;
    VkImage image = VK_NULL_HANDLE;
    VkImageLayout imageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkExtent2D extent = {};
    uint32_t bytesPerPixel = 0;
    VkAllocationCallbacks* allocator = nullptr;
};
} // namespace vvvv
