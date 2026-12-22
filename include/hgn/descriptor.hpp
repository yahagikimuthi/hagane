// This file is part of hagane.

// Copyright © 2026 yahagikimuthi

// hagane is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// hagane is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with hagane; see the
// file COPYING. If not, see <https://www.gnu.org/licenses/>.

#pragma once

#include <functional>

#include "hgn/builder/descriptor.hpp"
#include "hgn/raii/rendering.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class descriptor_set_layout final {
  public:
    descriptor_set_layout(raw::descriptor_set_layout& raw, raw::device& dev) noexcept
        : raw_{raw, dev} {}

    [[nodiscard]] auto get() noexcept -> raw::descriptor_set_layout& { return raw_; }

  private:
    raii::descriptor_set_layout raw_;
};

class descriptor_set final {
  public:
    descriptor_set(raw::descriptor_set& raw, raw::device& dev) noexcept
        : raw_{std::ref(raw)}, dev_{std::ref(dev)} {}

    [[nodiscard]] auto get_updator() noexcept -> descriptor_set_updator {
        return {get(), dev_.get()};
    }

    [[nodiscard]] auto get() noexcept -> raw::descriptor_set& { return raw_; }

  private:
    std::reference_wrapper<raw::descriptor_set> raw_;
    std::reference_wrapper<raw::device>         dev_;
};
}  // namespace hgn