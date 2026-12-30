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
#include <functional>

#include "hgn/builder/queue.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/surface.hpp"

namespace hgn {
class queue_family final {
  public:
    queue_family(std::uint32_t index, raw::physical_device& physical);

    [[nodiscard]] auto index() const noexcept -> std::uint32_t;

    [[nodiscard]] auto flags() const noexcept -> queue_flag_bits;

    [[nodiscard]] auto is_supporting_surface(surface_khr& surface
    ) noexcept -> std::expected<bool, result>;

    [[nodiscard]] auto operator==(const queue_family& other) const noexcept -> bool;

  private:
    std::uint32_t                                index_;
    VkQueueFamilyProperties                      properties_;
    std::reference_wrapper<raw::physical_device> physical_;
};

class queue final {
  public:
    explicit queue(raw::queue& raw) noexcept;

    [[nodiscard]] auto get_present_executor() noexcept -> present_executor;

    [[nodiscard]] auto get_submitter() noexcept -> submitter;

    [[nodiscard]] auto wait_idle() noexcept -> std::expected<void, result>;

    [[nodiscard]] auto get() noexcept -> raw::queue&;

  private:
    std::reference_wrapper<raw::queue> raw_;
};
}  // namespace hgn