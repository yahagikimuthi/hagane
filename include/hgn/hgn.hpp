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

#include <cassert>
#include <cstdint>
#include <expected>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <vulkan/vulkan.h>

#include "hgn/instance.hpp"

namespace hgn {
class instance_creator final {
  public:
    instance_creator() noexcept;

    /**
     * @throw std::bad_alloc
     */
    auto app_name(const std::string_view name) -> instance_creator&;

    auto app_version(
        const std::uint32_t major, const std::uint32_t minor, const std::uint32_t patch
    ) noexcept -> instance_creator&;

    /**
     * @throw std::bad_alloc
     */
    auto engine_name(const std::string_view name) -> instance_creator&;

    auto engine_version(
        const std::uint32_t major, const std::uint32_t minor, const std::uint32_t patch
    ) noexcept -> instance_creator&;

    /**
     * @throw std::bad_alloc
     */
    auto extensions(const std::span<const std::string_view> extensions) -> instance_creator&;

    /**
     * @throw std::bad_alloc
     */
    [[nodiscard]] auto create() -> std::expected<instance, result>;

  private:
    VkApplicationInfo        app_{};
    VkInstanceCreateInfo     info_{};
    std::string              app_name_;
    std::string              engine_name_;
    std::vector<const char*> extensions_;
};
}  // namespace hgn