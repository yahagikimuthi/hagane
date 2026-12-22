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

#include <vulkan/vulkan.h>

#include "hgn/raii/hardware.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class surface_khr final {
  public:
    surface_khr(raw::surface_khr& raw, raw::instance& instance) noexcept : raw_{raw, instance} {}

    [[nodiscard]] auto get() noexcept -> raw::surface_khr& { return raw_; }

  private:
    raii::surface_khr raw_;
};
}  // namespace hgn