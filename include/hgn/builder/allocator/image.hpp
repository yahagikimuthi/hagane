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
    explicit image_creator(raw::allocator& allocator) noexcept : allocator_{std::ref(allocator)} {
        info_.sType         = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        info_.imageType     = VK_IMAGE_TYPE_2D;
        info_.extent.depth  = 1;
        info_.mipLevels     = 1;
        info_.arrayLayers   = 1;
        info_.tiling        = VK_IMAGE_TILING_OPTIMAL;
        info_.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        info_.samples       = VK_SAMPLE_COUNT_1_BIT;
        info_.sharingMode   = VK_SHARING_MODE_EXCLUSIVE;
    }

    auto extent(const std::uint32_t width, const std::uint32_t height) noexcept -> image_creator& {
        info_.extent.width  = width;
        info_.extent.height = height;
        return *this;
    }

    auto extent(const extent2d e) noexcept -> image_creator& { return extent(e.width, e.height); }

    auto format(const format fmt) noexcept -> image_creator& {
        info_.format = static_cast<VkFormat>(fmt);
        return *this;
    }

    auto usage(const image_usage_flag_bits usage) noexcept -> image_creator& {
        info_.usage = static_cast<VkImageUsageFlagBits>(usage);
        return *this;
    }

    [[nodiscard]] auto create() noexcept -> std::expected<image, result> {
        auto image_alloc_info  = VmaAllocationCreateInfo{};
        image_alloc_info.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;

        auto* allocation = static_cast<raw::allocation*>(nullptr);
        auto* raw        = static_cast<raw::image*>(nullptr);

        return to_expected(
                   vmaCreateImage(
                       &allocator_.get(), &info_, &image_alloc_info, &raw, &allocation, nullptr
                   )
        )
            .transform([&]() noexcept -> image {
                return image{*raw, allocator_.get(), *allocation, info_};
            });
    }

  private:
    VkImageCreateInfo                      info_{};  // NOLINT
    std::reference_wrapper<raw::allocator> allocator_;
};
}  // namespace hgn