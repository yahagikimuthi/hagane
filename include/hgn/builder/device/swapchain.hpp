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

#include <array>
#include <cstdint>
#include <expected>
#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/enums.hpp"
#include "hgn/queue.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/swapchain.hpp"

namespace hgn {
class swapchain_khr_creator final {
  public:
    swapchain_khr_creator(
        raw::physical_device& physical, raw::device& dev, raw::surface_khr& surface
    ) noexcept;

    auto old_swapchain(swapchain_khr& swapchain) noexcept -> swapchain_khr_creator&;

    auto extent(const std::uint32_t width, const std::uint32_t height) noexcept
        -> swapchain_khr_creator&;

    auto extent(const extent2d e) noexcept -> swapchain_khr_creator&;

    auto surface_format(const format fmt, const color_space_khr color_space)
        -> swapchain_khr_creator&;

    auto present_mode(const present_mode_khr desired) -> swapchain_khr_creator&;

    auto queue_families(const queue_family& graphics, const queue_family& present) noexcept
        -> swapchain_khr_creator&;

    [[nodiscard]] auto create() noexcept -> std::expected<swapchain_khr, result>;

  private:
    VkSwapchainCreateInfoKHR                     info_{};  // NOLINT
    std::array<std::uint32_t, 2>                 queue_family_indices_{};
    std::reference_wrapper<raw::physical_device> physical_;
    std::reference_wrapper<raw::device>          dev_;
};
}  // namespace hgn