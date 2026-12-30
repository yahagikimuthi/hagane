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
#include <type_traits>
#include <utility>

#include <hgn/third_parties/vk_mem_alloc.h>
#include <vulkan/vulkan.h>

namespace hgn::detail {
template <typename T>
    requires std::is_scoped_enum_v<T>
[[nodiscard]] constexpr auto bit_or(const T a, const T b) noexcept -> T {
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
}  // namespace hgn::detail

namespace hgn {
[[nodiscard]] constexpr auto success(const VkResult res) noexcept -> bool {
    return res == VK_SUCCESS;
}

[[nodiscard]] constexpr auto fail(const VkResult res) noexcept -> bool {
    return not success(res);
}

enum class result : std::int32_t {
    error_out_of_date_khr = VK_ERROR_OUT_OF_DATE_KHR,
    suboptimal_khr        = VK_SUBOPTIMAL_KHR
};

[[nodiscard]] constexpr auto to_unexpected(const VkResult res) noexcept -> std::unexpected<result> {
    return std::unexpected{static_cast<result>(res)};
}

[[nodiscard]] constexpr auto to_expected(const VkResult res
) noexcept -> std::expected<void, result> {
    return success(res) ? std::expected<void, result>{} : std::unexpected{static_cast<result>(res)};
}

enum class queue_flag_bits : std::int32_t {  // NOLINT
    none     = 0,
    graphics = VK_QUEUE_GRAPHICS_BIT,
    compute  = VK_QUEUE_COMPUTE_BIT
};

[[nodiscard]] constexpr auto operator|(const queue_flag_bits a, const queue_flag_bits b) noexcept
    -> queue_flag_bits {
    return detail::bit_or(a, b);
}

[[nodiscard]] constexpr auto operator&(const queue_flag_bits a, const queue_flag_bits b) noexcept
    -> queue_flag_bits {
    return detail::bit_and(a, b);
}

enum class format : std::int32_t {  // NOLINT
    b8g8r8a8_srgb      = VK_FORMAT_B8G8R8A8_SRGB,
    d24_unorm_s8_uint  = VK_FORMAT_D24_UNORM_S8_UINT,
    d32_sfloat         = VK_FORMAT_D32_SFLOAT,
    d32_sfloat_s8_uint = VK_FORMAT_D32_SFLOAT_S8_UINT,
    r8g8b8a8_srgb      = VK_FORMAT_R8G8B8A8_SRGB,
    r32g32_sfloat      = VK_FORMAT_R32G32_SFLOAT,
    r32g32b32_sfloat   = VK_FORMAT_R32G32B32_SFLOAT,
    r8g8b8a8_unorm     = VK_FORMAT_R8G8B8A8_UNORM
};

enum class color_space_khr : std::int32_t {  // NOLINT
    srgb_nonlinear = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR
};

enum class present_mode_khr : std::int32_t {  // NOLINT
    mailbox = VK_PRESENT_MODE_MAILBOX_KHR
};

enum class image_layout : std::int32_t {
    color_attachment_optimal = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
    depth_attachment_optimal = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
    present_src_khr          = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
    shader_read_only_optimal = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
    transfer_dst_optimal     = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
    undefined                = VK_IMAGE_LAYOUT_UNDEFINED,
};

enum class image_aspect_flag_bits : std::int32_t {  // NOLINT
    color = VK_IMAGE_ASPECT_COLOR_BIT,
    depth = VK_IMAGE_ASPECT_DEPTH_BIT
};

[[nodiscard]] constexpr auto operator|(
    const image_aspect_flag_bits a, const image_aspect_flag_bits b
) noexcept -> image_aspect_flag_bits {
    return detail::bit_or(a, b);
}

constexpr auto operator|=(image_aspect_flag_bits& a, const image_aspect_flag_bits b) noexcept
    -> image_aspect_flag_bits& {
    const auto tmp = a | b;
    return a       = tmp;
}

enum class image_usage_flag_bits : std::int32_t {  // NOLINT
    depth_stencil_attachment = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
    transfer_dst             = VK_IMAGE_USAGE_TRANSFER_DST_BIT,
    sampled                  = VK_IMAGE_USAGE_SAMPLED_BIT
};

[[nodiscard]] constexpr auto operator|(
    const image_usage_flag_bits a, const image_usage_flag_bits b
) noexcept -> image_usage_flag_bits {
    return detail::bit_or(a, b);
}

enum class buffer_usage_flag_bits : std::int32_t {  // NOLINT
    vertex         = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
    index          = VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
    uniform        = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
    transfer_src   = VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
    transfer_dst   = VK_BUFFER_USAGE_TRANSFER_DST_BIT,
    storage_buffer = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT
};

[[nodiscard]] constexpr auto operator|(
    const buffer_usage_flag_bits a, const buffer_usage_flag_bits b
) noexcept -> buffer_usage_flag_bits {
    return detail::bit_or(a, b);
}

enum class allocation_create_flag_bits : std::int32_t {  // NOLINT
    none                         = 0,
    host_access_sequential_write = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT,
    mapped                       = VMA_ALLOCATION_CREATE_MAPPED_BIT
};

[[nodiscard]] constexpr auto operator|(
    const allocation_create_flag_bits a, const allocation_create_flag_bits b
) noexcept -> allocation_create_flag_bits {
    return detail::bit_or(a, b);
}

enum class memory_usage : std::int32_t {  // NOLINT
    none   = VMA_MEMORY_USAGE_AUTO,
    device = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
    host   = VMA_MEMORY_USAGE_AUTO_PREFER_HOST
};

enum class shader_stage_flag_bits : std::int32_t {  // NOLINT
    vertex   = VK_SHADER_STAGE_VERTEX_BIT,
    fragment = VK_SHADER_STAGE_FRAGMENT_BIT,
    compute  = VK_SHADER_STAGE_COMPUTE_BIT
};

[[nodiscard]] constexpr auto operator|(
    const shader_stage_flag_bits a, const shader_stage_flag_bits b
) noexcept -> shader_stage_flag_bits {
    return detail::bit_or(a, b);
}

enum class descriptor_type : std::int32_t {  // NOLINT
    uniform_buffer = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
    storage_buffer = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
    sampled_image  = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
    sampler        = VK_DESCRIPTOR_TYPE_SAMPLER
};

enum class pipeline_stage_flag_bits : std::int32_t {  // NOLINT
    top_of_pipe             = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
    color_attachment_output = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
    bottom_of_pipe          = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
    compute_shader          = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
    vertex_input            = VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
    vertex_shader           = VK_PIPELINE_STAGE_VERTEX_SHADER_BIT,
    fragment_shader         = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
    transfer                = VK_PIPELINE_STAGE_TRANSFER_BIT,
    early_fragment_tests    = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT
};

enum class pipeline_bind_point : std::int32_t {  // NOLINT
    graphics = VK_PIPELINE_BIND_POINT_GRAPHICS,
    compute  = VK_PIPELINE_BIND_POINT_COMPUTE
};

enum class access_flag_bits : std::int32_t {  // NOLINT
    none                           = 0,
    color_attachment_write         = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
    transfer_write                 = VK_ACCESS_TRANSFER_WRITE_BIT,
    shader_write                   = VK_ACCESS_SHADER_WRITE_BIT,
    shader_read                    = VK_ACCESS_SHADER_READ_BIT,
    depth_stencil_attachment_write = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT
};

[[nodiscard]] constexpr auto operator|(const access_flag_bits a, const access_flag_bits b) noexcept
    -> access_flag_bits {
    return detail::bit_or(a, b);
}

using extent2d = VkExtent2D;
}  // namespace hgn