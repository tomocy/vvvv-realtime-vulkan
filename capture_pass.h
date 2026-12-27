#pragma once

#include <vulkan/vulkan_core.h>

namespace vvvv {
struct CapturePass {
public:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void record(VkCommandBuffer /* commandBuffer */) const noexcept
    {
    }
};
} // namespace vvvv
