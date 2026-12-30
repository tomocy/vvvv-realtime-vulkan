#pragma once

#include <type_traits>
#include <vulkan/vulkan_core.h>

namespace vvvv {
template <typename PFN>
    requires std::is_function_v<std::remove_pointer_t<PFN>>
[[nodiscard]] PFN resolveVkInstanceProcAddr(VkInstance instance, const char* name) noexcept
{
    return reinterpret_cast<PFN>(vkGetInstanceProcAddr(instance, name)); // NOLINT(cppcoreguidelines-pro-type-reinterpret-cast)
}
} // namespace vvvv
