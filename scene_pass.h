#pragma once

#include <vulkan/vulkan_core.h>

#include "error.h"
#include "result.h"

namespace vvvv {
struct ScenePass {
public:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void record(VkCommandBuffer /* commandBuffer */) const noexcept
    {
    }
};
} // namespace vvvv

namespace vvvv {
struct CreateScenePass {
public:
    Result::Either<ScenePass, Error> operator()() const noexcept
    {
        return Result::OK(ScenePass {});
    }
};
} // namespace vvvv
