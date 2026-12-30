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

#include <vulkan/vulkan.h>

#include "hgn/enums.hpp"
#include "hgn/image.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class image_view_creator final {
  public:
    explicit image_view_creator(raw::device& dev) noexcept;

    [[nodiscard]] auto aspect_mask(const image_aspect_flag_bits aspect
    ) noexcept -> image_view_creator&;

    // 元となる画像
    auto image(borrowed_image image) noexcept -> image_view_creator&;

    // ビット解釈の設定
    auto format(const format fmt) noexcept -> image_view_creator&;

    [[nodiscard]] auto create() const noexcept -> std::expected<image_view, result>;

  private:
    VkImageViewCreateInfo               info_{};
    std::reference_wrapper<raw::device> dev_;
};
}  // namespace hgn