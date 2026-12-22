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

#include <vulkan/vulkan.h>

#include "hgn/enums.hpp"
#include "hgn/raii/image.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class image final {
  public:
    image(
        raw::image&              raw,
        raw::allocator&          allocator,
        raw::allocation&         alloc,
        const VkImageCreateInfo& info
    ) noexcept
        : raw_{raw, allocator, alloc}, info_{info} {}

    [[nodiscard]] auto format() const noexcept -> format {
        return static_cast<enum format>(info_.format);
    }

    [[nodiscard]] auto usage() const noexcept -> image_usage_flag_bits {
        return static_cast<image_usage_flag_bits>(info_.usage);
    }

    [[nodiscard]] auto extent() const noexcept -> extent2d {
        return {.width = info_.extent.width, .height = info_.extent.height};
    }

    [[nodiscard]] auto get() noexcept -> raw::image& { return raw_; }

  private:
    raii::image       raw_;
    VkImageCreateInfo info_;
};

class borrowed_image final {
  public:
    explicit borrowed_image(raw::image& raw) noexcept : raw_{std::ref(raw)} {}

    borrowed_image(image& img) noexcept : raw_{std::ref(img.get())} {}

    [[nodiscard]] auto get() noexcept -> raw::image& { return raw_; }

  private:
    std::reference_wrapper<raw::image> raw_;
};

class image_view final {
  public:
    image_view(raw::image_view& raw, raw::device& dev, const VkImageViewCreateInfo& info) noexcept
        : raw_{raw, dev}, info_{info} {}

    [[nodiscard]] auto format() const noexcept -> format {
        return static_cast<enum format>(info_.format);
    }

    [[nodiscard]] auto aspect_mask() const noexcept -> image_aspect_flag_bits {
        return static_cast<image_aspect_flag_bits>(info_.subresourceRange.aspectMask);
    }

    [[nodiscard]] auto image() const noexcept -> raw::image& { return *info_.image; }

    [[nodiscard]] auto get() noexcept -> raw::image_view& { return raw_; }

  private:
    raii::image_view      raw_;
    VkImageViewCreateInfo info_;
};

class sampler final {
  public:
    sampler(raw::sampler& raw, raw::device& dev) noexcept : raw_{raw, dev} {}

    [[nodiscard]] auto get() noexcept -> raw::sampler& { return raw_; }

  private:
    raii::sampler raw_;
};
}  // namespace hgn