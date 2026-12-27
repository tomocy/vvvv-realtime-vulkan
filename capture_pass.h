#pragma once

#include <functional>
#include <vulkan/vulkan_core.h>

#include "error.h"
#include "result.h"

namespace vvvv {
struct CapturePass {
public:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void record(VkCommandBuffer /* commandBuffer */) const noexcept
    {
    }
};
} // namespace vvvv

namespace vvvv {
struct CreateCapturePass {
public:
    Result::Either<CapturePass, Error> operator()() const noexcept
    {
        return Result::OK(CapturePass());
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
};
} // namespace vvvv
