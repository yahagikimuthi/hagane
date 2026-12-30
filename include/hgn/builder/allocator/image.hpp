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

#include <vulkan/vulkan.h>

#include "hgn/enums.hpp"
#include "hgn/image.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class image_creator final {
  public:
    explicit image_creator(raw::allocator& allocator) noexcept;

    auto extent(const std::uint32_t width, const std::uint32_t height) noexcept -> image_creator&;

    auto extent(const extent2d e) noexcept -> image_creator&;

    auto format(const format fmt) noexcept -> image_creator&;

    auto usage(const image_usage_flag_bits usage) noexcept -> image_creator&;

    [[nodiscard]] auto create() -> std::expected<image, result>;

  private:
    VkImageCreateInfo                      info_{};  // NOLINT
    std::reference_wrapper<raw::allocator> allocator_;
};
}  // namespace hgn