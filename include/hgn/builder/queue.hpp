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
#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/command.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/swapchain.hpp"
#include "hgn/sync.hpp"

namespace hgn {
class present_executor final {
  public:
    explicit present_executor(raw::queue& queue) noexcept;

    auto swapchain(swapchain_khr& swapchain) noexcept -> present_executor&;

    auto wait_semaphore(semaphore& semaphore) noexcept -> present_executor&;

    auto image_index(const std::uint32_t index) noexcept -> present_executor&;

    auto present() noexcept -> std::expected<void, result>;

  private:
    VkPresentInfoKHR                   info_{};
    std::uint32_t                      image_index_{};
    raw::swapchain_khr*                swapchain_{};
    raw::semaphore*                    wait_semaphore_{};
    std::reference_wrapper<raw::queue> queue_;
};

class submitter final {
  public:
    explicit submitter(raw::queue& queue) noexcept;

    auto command_buffer(command_buffer& buffer) noexcept -> submitter&;

    auto wait_semaphore(semaphore& wait) noexcept -> submitter&;

    auto signal_semaphore(semaphore& signal) noexcept -> submitter&;

    auto wait_stage(const pipeline_stage_flag_bits stage) noexcept -> submitter&;

    [[nodiscard]] auto submit(fence& fence) noexcept -> std::expected<void, result>;

    [[nodiscard]] auto submit() noexcept -> std::expected<void, result>;

  private:
    VkSubmitInfo                       info_{};
    raw::command_buffer*               cmd_{};
    raw::semaphore*                    wait_{};
    raw::semaphore*                    signal_{};
    VkPipelineStageFlagBits            wait_stage_{};
    std::reference_wrapper<raw::queue> queue_;
};
}  // namespace hgn