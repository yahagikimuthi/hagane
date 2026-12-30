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
#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/image.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class begin_renderer final {
  public:
    explicit begin_renderer(raw::command_buffer& buffer) noexcept;

    auto color_image_view(image_view& view) noexcept -> begin_renderer&;

    auto clear_color(const float r, const float g, const float b, const float a) noexcept
        -> begin_renderer&;

    auto extent(const std::uint32_t width, const std::uint32_t height) noexcept -> begin_renderer&;

    auto extent(const extent2d e) noexcept -> begin_renderer&;

    auto depth_image_view(image_view& view) noexcept -> begin_renderer&;

    void begin() noexcept;

  private:
    std::reference_wrapper<raw::command_buffer> buffer_;
    VkRenderingInfo                             info_{};
    VkRenderingAttachmentInfo                   color_attachment_{};
    VkRenderingAttachmentInfo                   depth_attachment_{};
};
}  // namespace hgn