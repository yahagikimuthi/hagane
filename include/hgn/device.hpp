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
#include <span>

#include "hgn/builder/device/descriptor.hpp"
#include "hgn/builder/device/descriptor_pool.hpp"
#include "hgn/builder/device/image_view.hpp"
#include "hgn/builder/device/pipeline.hpp"
#include "hgn/builder/device/pipeline_layout.hpp"
#include "hgn/builder/device/swapchain.hpp"
#include "hgn/command.hpp"
#include "hgn/compute.hpp"
#include "hgn/enums.hpp"
#include "hgn/image.hpp"
#include "hgn/queue.hpp"
#include "hgn/raii/hardware.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/rendering.hpp"
#include "hgn/surface.hpp"
#include "hgn/sync.hpp"

namespace hgn {
class device final {
  public:
    device(raw::device& raw, raw::physical_device& physical) noexcept;

    [[nodiscard]] auto get_queue(const queue_family& family) noexcept -> queue;

    [[nodiscard]] auto create_semaphore() noexcept -> std::expected<semaphore, result>;

    [[nodiscard]] auto create_fence() noexcept -> std::expected<fence, result>;

    [[nodiscard]] auto get_swapchain_creator(surface_khr& surface
    ) noexcept -> swapchain_khr_creator;

    [[nodiscard]] auto create_command_pool(const queue_family& family
    ) noexcept -> std::expected<command_pool, result>;

    [[nodiscard]] auto get_image_view_creator() noexcept -> image_view_creator;

    [[nodiscard]] auto create_shader(const std::span<const char> codes
    ) noexcept -> std::expected<shader_module, result>;

    [[nodiscard]] auto get_pipeline_layout_creator() noexcept -> pipeline_layout_creator;

    [[nodiscard]] auto get_graphics_pipeline_creator() noexcept -> graphics_pipeline_creator;

    [[nodiscard]] auto create_compute_pipeline(
        pipeline_layout& layout, shader_module& compute_shader
    ) noexcept -> std::expected<compute_pipeline, result>;

    [[nodiscard]] auto get_descriptor_set_layout_creator() noexcept
        -> descriptor_set_layout_creator;

    [[nodiscard]] auto get_descriptor_pool_creator() noexcept -> descriptor_pool_creator;

    [[nodiscard]] auto create_sampler() noexcept -> std::expected<sampler, result>;

    [[nodiscard]] auto wait_idle() noexcept -> std::expected<void, result>;

    [[nodiscard]] auto get() noexcept -> raw::device&;

    [[nodiscard]] auto init_physical() noexcept -> raw::physical_device&;

  private:
    raii::device                                 raw_;
    std::reference_wrapper<raw::physical_device> physical_;
};
}  // namespace hgn