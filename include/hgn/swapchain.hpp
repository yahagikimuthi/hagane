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

#include <cstdint>
#include <expected>
#include <vector>

#include "hgn/enums.hpp"
#include "hgn/image.hpp"
#include "hgn/raii/image.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/sync.hpp"

namespace hgn {
class swapchain_khr final {
  public:
    swapchain_khr(
        raw::swapchain_khr& raw,
        raw::device&        dev,
        const std::uint32_t width,
        const std::uint32_t height,
        const format        fmt
    ) noexcept;

    [[nodiscard]] auto get_images() -> std::expected<std::vector<borrowed_image>, result>;

    [[nodiscard]] auto acquire_next_image(semaphore& semaphore
    ) noexcept -> std::expected<std::uint32_t, result>;

    [[nodiscard]] auto image_format() const noexcept -> format;

    [[nodiscard]] auto extent() const noexcept -> extent2d;

    [[nodiscard]] auto get() noexcept -> raw::swapchain_khr&;

  private:
    raii::swapchain_khr raw_;
    extent2d            extent_;
    format              image_format_;
};
}  // namespace hgn