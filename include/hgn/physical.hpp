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
#include <functional>
#include <string>
#include <vector>

#include <vulkan/vulkan.h>

#include "hgn/device.hpp"
#include "hgn/enums.hpp"
#include "hgn/queue.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/surface.hpp"

namespace hgn {
class physical_device final {
  public:
    explicit physical_device(raw::physical_device& raw) noexcept;

    [[nodiscard]] auto name() -> std::string;

    [[nodiscard]] auto is_supporting_depth_format(const format fmt) noexcept -> bool;

    [[nodiscard]] auto get_queue_families() -> std::vector<queue_family>;

    [[nodiscard]] auto create_device(
        const queue_family& family, bool use_rendering = false
    ) noexcept -> std::expected<device, result>;

    [[nodiscard]] auto current_extent(surface_khr& surface
    ) noexcept -> std::expected<extent2d, result>;

    [[nodiscard]] auto get() noexcept -> raw::physical_device&;

  private:
    std::reference_wrapper<raw::physical_device> raw_;
};
}  // namespace hgn