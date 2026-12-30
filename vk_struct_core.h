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
