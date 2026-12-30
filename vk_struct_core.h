#pragma once

#include <concepts>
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
    v.pNext;
} && requires(T& v) {
    { std::invoke(VkStructOptions<T>::sType(), v) } -> std::same_as<void>;
};

template <typename T, typename... Fs>
    requires VkStructConcept<T>
    && (std::invocable<Fs&, T&> && ...)
    && (std::same_as<std::invoke_result_t<Fs&, T&>, void> && ...)
constexpr T vkStruct(Fs&&... fs) noexcept((std::is_nothrow_invocable_v<Fs&, T&> && ...))
{
    T v {};
    std::invoke(VkStructOptions<T>::sType(), v);
    (std::invoke(std::forward<Fs>(fs), v), ...);
    return v;
}
} // namespace vvvv

namespace vvvv {
template <VkStructConcept T>
constexpr void* chainVkStructs(T& v) noexcept
{
    v.pNext = nullptr;
    return &v;
}

template <VkStructConcept T, VkStructConcept... Ts>
constexpr void* chainVkStructs(T& v, Ts&... rest) noexcept
{
    v.pNext = chainVkStructs(rest...);
    return &v;
}
} // namespace vvvv
