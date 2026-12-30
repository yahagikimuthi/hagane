// This file is part of hagane.

// Copyright © 2026 yahagikimuthi

// hagane is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// hagane is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with hagane. If not, see
// <https://www.gnu.org/licenses/>.

#pragma once

#include <expected>
#include <vector>

#include "hgn/allocator.hpp"
#include "hgn/device.hpp"
#include "hgn/enums.hpp"
#include "hgn/physical.hpp"
#include "hgn/raii/hardware.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class instance final {
  public:
    explicit instance(raw::instance& raw) noexcept;

    [[nodiscard]] auto get_physicals() -> std::expected<std::vector<physical_device>, result>;

    [[nodiscard]] auto create_allocator(device& dev) -> std::expected<allocator, result>;

    [[nodiscard]] auto get() noexcept -> raw::instance&;

  private:
    raii::instance raw_;
};
}  // namespace hgn