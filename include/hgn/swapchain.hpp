// This file is part of hagane.

// Copyright © 2026 yahagikimuthi

// hagane is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// hagane is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with hagane; see the file
// COPYING. If not, see <https://www.gnu.org/licenses/>.

#pragma once

#include <cassert>
#include <cstdint>
#include <expected>
#include <limits>
#include <ranges>
#include <vector>

#include <vulkan/vulkan.h>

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
    ) noexcept
        : raw_{raw, dev}, extent_{.width = width, .height = height}, image_format_{fmt} {}

    [[nodiscard]] auto get_images() noexcept -> std::expected<std::vector<borrowed_image>, result> {
        auto count = std::uint32_t{};
        if (const auto res = vkGetSwapchainImagesKHR(&raw_.init_device(), &get(), &count, nullptr);
            res != VK_SUCCESS) {
            return to_unexpected(res);
        }
        auto raws = std::vector<raw::image*>(count);
        if (const auto res =
                vkGetSwapchainImagesKHR(&raw_.init_device(), &get(), &count, raws.data());
            res != VK_SUCCESS) {
            return to_unexpected(res);
        }

        return raws | std::views::transform([](raw::image* raw) noexcept -> borrowed_image {
                   assert(raw != nullptr);
                   return borrowed_image{*raw};
               }) |
               std::ranges::to<std::vector>();
    }

    [[nodiscard]] auto acquire_next_image(semaphore& semapho
    ) noexcept -> std::expected<std::uint32_t, result> {
        auto index = std::uint32_t{};
        return to_expected(vkAcquireNextImageKHR(
                               &raw_.init_device(),
                               &get(),
                               std::numeric_limits<std::uint32_t>::max(),
                               &semapho.get(),
                               nullptr,
                               &index
                           ))
            .transform([&]() noexcept -> std::uint32_t { return index; });
    }

    [[nodiscard]] auto image_format() const noexcept -> format { return image_format_; }

    [[nodiscard]] auto extent() const noexcept -> extent2d { return extent_; }

    [[nodiscard]] auto width() const noexcept -> std::uint32_t { return extent_.width; }

    [[nodiscard]] auto height() const noexcept -> std::uint32_t { return extent_.height; }

    [[nodiscard]] auto get() noexcept -> raw::swapchain_khr& { return raw_; }

  private:
    raii::swapchain_khr raw_;
    extent2d            extent_;
    format              image_format_;
};
}  // namespace hgn