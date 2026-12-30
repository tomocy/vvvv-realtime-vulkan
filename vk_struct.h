#pragma once

#include <vulkan/vulkan_core.h>

#include "vk_struct_barrier.h" // IWYU pragma: export
#include "vk_struct_buffer.h" // IWYU pragma: export
#include "vk_struct_command.h" // IWYU pragma: export
#include "vk_struct_copy.h" // IWYU pragma: export
#include "vk_struct_core.h" // IWYU pragma: export
#include "vk_struct_debug.h" // IWYU pragma: export
#include "vk_struct_device.h" // IWYU pragma: export
#include "vk_struct_fence.h" // IWYU pragma: export
#include "vk_struct_image.h" // IWYU pragma: export
#include "vk_struct_instance.h" // IWYU pragma: export
#include "vk_struct_memory.h" // IWYU pragma: export
#include "vk_struct_pipeline.h" // IWYU pragma: export
#include "vk_struct_queue.h" // IWYU pragma: export
#include "vk_struct_rendering.h" // IWYU pragma: export
#include "vk_struct_shader.h" // IWYU pragma: export

namespace vvvv {
template <>
struct VkStructOptions<VkQueueFamilyProperties2> {
    static constexpr auto sType() noexcept
    {
        return [](VkQueueFamilyProperties2& v) constexpr { v.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2; };
    }
};

} // namespace vvvv
