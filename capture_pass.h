#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <type_traits>
#include <utility>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "result.h"
#include "scoped.h"
#include "vk_barrier.h"
#include "vk_buffer.h"
#include "vk_copy.h"
#include "vk_memory.h"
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
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1,
        };

        {
            const auto barriers = std::to_array({
                vkStructZero<VkImageMemoryBarrier2>([&](auto& v) {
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

            VkPipelineBarrier()
                .with([&](auto& opts) {
                    opts.info.imageMemoryBarrierCount = barriers.size();
                    opts.info.pImageMemoryBarriers = barriers.data();
                })
                .record(commandBuffer);
        }
        {
            const auto regions = std::to_array({
                vkStructZero<VkBufferImageCopy2>([&](auto& v) {
                    v.imageSubresource = VkImageSubresourceLayers {
                        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                        .mipLevel = 0,
                        .baseArrayLayer = 0,
                        .layerCount = 1,
                    };
                    v.imageExtent = VkExtent3D { .width = extent_.width, .height = extent_.height, .depth = 1 };
                }),
            });

            CopyVkImageToVkBuffer()
                .with([&](auto& opts) {
                    opts.info.srcImage = image_;
                    opts.info.srcImageLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
                    opts.info.dstBuffer = stagingBuffer_.value().value;
                    opts.info.regionCount = regions.size();
                    opts.info.pRegions = regions.data();
                })
                .record(commandBuffer);
        }
        {
            const auto bufferBarriers = std::to_array({
                vkStructZero<VkBufferMemoryBarrier2>([&](auto& v) {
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
                vkStructZero<VkImageMemoryBarrier2>([&](auto& v) {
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

            VkPipelineBarrier()
                .with([&](auto& opts) {
                    opts.info.bufferMemoryBarrierCount = bufferBarriers.size();
                    opts.info.pBufferMemoryBarriers = bufferBarriers.data();
                    opts.info.imageMemoryBarrierCount = imageBarriers.size();
                    opts.info.pImageMemoryBarriers = imageBarriers.data();
                })
                .record(commandBuffer);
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
                auto r = CreateVkBuffer(device)
                             .with([&](auto& opts) {
                                 opts.info.size = static_cast<VkDeviceSize>(extent.width) * extent.height * bytesPerPixel;
                                 opts.info.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
                                 opts.info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
                                 opts.allocator = allocator;
                             })();
                if (!r.isOK()) {
                    return Result::Error(Error::wrap("creating VkBuffer for staging buffer", r.error()));
                }

                buffer = std::move(r.ok());
            }

            Scoped<VkDeviceMemory> memory {};
            {
                auto reqs = vkStructZero<VkMemoryRequirements2>();
                const auto info = vkStructZero<VkBufferMemoryRequirementsInfo2>([&](auto& v) {
                    v.buffer = buffer.value();
                });
                vkGetBufferMemoryRequirements2(device, &info, &reqs);

                uint32_t typeIndex = 0;
                {
                    const auto r = FindVkDeviceMemoryTypeIndex(physicalDevice)
                                       .with([&](auto& opts) {
                                           opts.typeBits = reqs.memoryRequirements.memoryTypeBits;
                                           opts.propFlags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
                                       })();
                    if (!r.isOK()) {
                        return Result::Error(Error::wrap("finding VkDeviceMemory type index for staging buffer", r.error()));
                    }

                    typeIndex = r.ok();
                }

                {
                    auto r = AllocateVkDeviceMemory(device)
                                 .with([&](auto& opts) {
                                     opts.info.allocationSize = reqs.memoryRequirements.size;
                                     opts.info.memoryTypeIndex = typeIndex;
                                     opts.allocator = allocator;
                                 })();
                    if (!r.isOK()) {
                        return Result::Error(Error::wrap("allocating VkDeviceMemory for staging buffer", r.error()));
                    }

                    memory = std::move(r.ok());
                }
            }
            {
                const auto infos = std::to_array({
                    vkStructZero<VkBindBufferMemoryInfo>([&](auto& v) {
                        v.buffer = buffer.value();
                        v.memory = memory.value();
                    }),
                });

                const auto err = BindVkBufferMemory(device)
                                     .with([&](auto& opts) {
                                         opts.infos = infos;
                                     })();
                if (err.has()) {
                    return Result::Error(Error::wrap("binding VkBuffer memory for staging buffer", err));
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
            auto r = MapVkDeviceMemory(device, stagingBuffer.value().memory)();
            if (!r.isOK()) {
                return Result::Error(Error::wrap("mapping VkDeviceMemory for staging buffer", r.error()));
            }

            stagingPixels = std::move(r.ok());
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
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkImage image = VK_NULL_HANDLE;
    VkImageLayout imageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkExtent2D extent = {};
    uint32_t bytesPerPixel = 0;
    VkAllocationCallbacks* allocator = nullptr;
};
} // namespace vvvv
