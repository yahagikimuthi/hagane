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
#include <cstddef>
#include <cstdint>
#include <expected>
#include <functional>
#include <ranges>

#include <vulkan/vulkan.h>

#include "hgn/buffer.hpp"
#include "hgn/builder/command/begin_render.hpp"
#include "hgn/builder/command/buffer_barrier.hpp"
#include "hgn/builder/command/image_barrier.hpp"
#include "hgn/compute.hpp"
#include "hgn/descriptor.hpp"
#include "hgn/enums.hpp"
#include "hgn/image.hpp"
#include "hgn/raii/command.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/rendering.hpp"

namespace hgn {
class command_buffer final {
  public:
    explicit command_buffer(raw::command_buffer& raw) noexcept;

    [[nodiscard]] auto begin() noexcept -> std::expected<void, result>;

    [[nodiscard]] auto get_image_barrier_executor(borrowed_image image
    ) noexcept -> image_barrier_executor;

    [[nodiscard]] auto get_buffer_barrier_executor(buffer& buffer
    ) noexcept -> buffer_barrier_executor;

    [[nodiscard]] auto get_begin_renderer() noexcept -> begin_renderer;

    void bind_pipeline(graphics_pipeline& pipe) noexcept;

    void bind_pipeline(compute_pipeline& pipe) noexcept;

    void bind_vertex_buffer(buffer& buffer) noexcept;

    void bind_index_buffer(buffer& buffer) noexcept;

    template <std::size_t N>
    void bind_descriptor_sets(
        pipeline_layout&              layout,
        std::array<descriptor_set, N> sets,
        const pipeline_bind_point     point,
        const std::uint32_t           first_set = 0
    ) noexcept {
        auto raws = std::array<raw::descriptor_set*, N>{};

        for (const auto& [raw, set] : std::views::zip(raws, sets)) raw = &set.get();

        vkCmdBindDescriptorSets(
            &get(),
            static_cast<VkPipelineBindPoint>(point),
            &layout.get(),
            first_set,
            static_cast<std::uint32_t>(N),
            raws.data(),
            0,
            nullptr
        );
    }

    void cpy_buffer_to_image(
        buffer& buffer, image& image, std::uint32_t width, std::uint32_t height
    ) noexcept;

    void cpy_buffer(buffer& from, buffer& to) noexcept;

    template <typename T>
    void push_constants(
        pipeline_layout& layout, const shader_stage_flag_bits flag, const T& constant
    ) noexcept {
        vkCmdPushConstants(
            &get(),
            &layout.get(),
            static_cast<VkShaderStageFlagBits>(flag),
            0,
            sizeof(constant),
            &constant
        );
    }

    void draw(
        const std::uint32_t vertex_count,
        const std::uint32_t instance_count,
        const std::uint32_t vertex_offset,
        const std::uint32_t first_instance = 0
    ) noexcept;

    void draw_indexed(
        const std::uint32_t index_count,
        const std::uint32_t instance_count,
        const std::uint32_t first_index,
        const std::uint32_t vertex_offset,
        const std::uint32_t first_instance = 0
    ) noexcept;

    void set_extent(const extent2d extent) noexcept;

    void end_rendering() noexcept;

    [[nodiscard]] auto end() noexcept -> std::expected<void, result>;

    void dispatch(
        const std::uint32_t x, const std::uint32_t y = 1, const std::uint32_t z = 1
    ) noexcept;

    [[nodiscard]] auto get() noexcept -> raw::command_buffer&;

  private:
    std::reference_wrapper<raw::command_buffer> raw_;
};

class command_pool final {
  public:
    command_pool(raw::command_pool& raw, raw::device& dev) noexcept;

    [[nodiscard]] auto get_buffer() noexcept -> std::expected<command_buffer, result>;

    [[nodiscard]] auto get() noexcept -> raw::command_pool&;

  private:
    raii::command_pool raw_;
};
}  // namespace hgn