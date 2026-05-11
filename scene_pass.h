#pragma once

#include "error.h"
#include "result.h"

namespace vvvv {
struct ScenePass { };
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
