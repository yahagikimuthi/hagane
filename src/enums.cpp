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

#include "hgn/enums.hpp"

#include <expected>
#include <type_traits>
#include <utility>

#include <hgn/third_parties/vk_mem_alloc.h>
#include <vulkan/vulkan.h>

namespace {
template <typename T>
    requires std::is_scoped_enum_v<T>
[[nodiscard]] auto bit_or(const T a, const T b) noexcept -> T {
    const auto raw_a = std::to_underlying(a);
    const auto raw_b = std::to_underlying(b);
    return static_cast<T>(raw_a | raw_b);
}

template <typename T>
    requires std::is_scoped_enum_v<T>
[[nodiscard]] constexpr auto bit_and(const T a, const T b) noexcept -> T {
    const auto raw_a = std::to_underlying(a);
    const auto raw_b = std::to_underlying(b);
    return static_cast<T>(raw_a & raw_b);
}
}  // namespace

namespace hgn {
[[nodiscard]] auto success(const VkResult res) noexcept -> bool {
    return res == VK_SUCCESS;
}

[[nodiscard]] auto fail(const VkResult res) noexcept -> bool {
    return not success(res);
}

[[nodiscard]] auto to_unexpected(const VkResult res) noexcept -> std::unexpected<result> {
    return std::unexpected{static_cast<result>(res)};
}

[[nodiscard]] auto to_expected(const VkResult res) noexcept -> std::expected<void, result> {
    return success(res) ? std::expected<void, result>{} : std::unexpected{static_cast<result>(res)};
}

[[nodiscard]] auto operator|(const queue_flag_bits a, const queue_flag_bits b) noexcept
    -> queue_flag_bits {
    return bit_or(a, b);
}

[[nodiscard]] auto operator&(const queue_flag_bits a, const queue_flag_bits b) noexcept
    -> queue_flag_bits {
    return bit_and(a, b);
}

[[nodiscard]] auto operator|(
    const image_aspect_flag_bits a, const image_aspect_flag_bits b
) noexcept -> image_aspect_flag_bits {
    return bit_or(a, b);
}

auto operator|=(image_aspect_flag_bits& a, const image_aspect_flag_bits b) noexcept
    -> image_aspect_flag_bits& {
    const auto tmp = a | b;
    return a       = tmp;
}

[[nodiscard]] auto operator|(const image_usage_flag_bits a, const image_usage_flag_bits b) noexcept
    -> image_usage_flag_bits {
    return bit_or(a, b);
}

[[nodiscard]] auto operator|(
    const buffer_usage_flag_bits a, const buffer_usage_flag_bits b
) noexcept -> buffer_usage_flag_bits {
    return bit_or(a, b);
}

[[nodiscard]] auto operator|(
    const allocation_create_flag_bits a, const allocation_create_flag_bits b
) noexcept -> allocation_create_flag_bits {
    return bit_or(a, b);
}

[[nodiscard]] auto operator|(
    const shader_stage_flag_bits a, const shader_stage_flag_bits b
) noexcept -> shader_stage_flag_bits {
    return bit_or(a, b);
}

[[nodiscard]] auto operator|(const access_flag_bits a, const access_flag_bits b) noexcept
    -> access_flag_bits {
    return bit_or(a, b);
}
}  // namespace hgn