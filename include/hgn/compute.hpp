#pragma once

#include "hgn/raii/rendering.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class compute_pipeline final {
  public:
    compute_pipeline(raw::pipeline& raw, raw::device& dev) noexcept : raw_{raw, dev} {}

    [[nodiscard]] auto get() noexcept -> raw::pipeline& { return raw_; }

  private:
    raii::pipeline raw_;
};
}  // namespace hgn