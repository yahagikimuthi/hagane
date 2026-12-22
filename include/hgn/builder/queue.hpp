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
#include <optional>

#include <vulkan/vulkan.h>

#include "hgn/command.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/swapchain.hpp"
#include "hgn/sync.hpp"

namespace hgn {
class present_executor final {
  public:
    explicit present_executor(raw::queue& queue) noexcept : queue_{std::ref(queue)} {
        info_.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    }

    auto swapchain(swapchain_khr& swapchain) noexcept -> present_executor& {
        swapchain_ = swapchain.get();
        return *this;
    }

    auto wait_semaphore(semaphore& semaphore) noexcept -> present_executor& {
        wait_semaphore_ = semaphore.get();
        return *this;
    }

    auto image_index(const std::uint32_t index) noexcept -> present_executor& {
        image_index_ = index;
        return *this;
    }

    auto present() noexcept -> std::expected<void, result> {
        auto* p_swapchain = static_cast<raw::swapchain_khr*>(nullptr);
        auto* p_semaphore = static_cast<raw::semaphore*>(nullptr);

        if (swapchain_) {
            p_swapchain          = &*swapchain_;
            info_.pSwapchains    = &p_swapchain;
            info_.swapchainCount = 1;
        }
        if (wait_semaphore_) {
            p_semaphore              = &*wait_semaphore_;
            info_.pWaitSemaphores    = &p_semaphore;
            info_.waitSemaphoreCount = 1;
        }

        info_.pImageIndices = &image_index_;

        return to_expected(vkQueuePresentKHR(&queue_.get(), &info_));
    }

  private:
    VkPresentInfoKHR                   info_{};
    std::uint32_t                      image_index_{};
    std::optional<raw::swapchain_khr&> swapchain_;
    std::optional<raw::semaphore&>     wait_semaphore_;
    std::reference_wrapper<raw::queue> queue_;
};

class submitter final {
  public:
    explicit submitter(raw::queue& queue) noexcept : queue_{std::ref(queue)} {
        info_.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    }

    auto command_buffer(command_buffer& buffer) noexcept -> submitter& {
        cmd_buffer_ = buffer.get();
        return *this;
    }

    auto wait_semaphore(semaphore& wait) noexcept -> submitter& {
        wait_ = wait.get();
        return *this;
    }

    auto signal_semaphore(semaphore& signal) noexcept -> submitter& {
        signal_ = signal.get();
        return *this;
    }

    auto wait_stage(const pipeline_stage_flag_bits stage) noexcept -> submitter& {
        wait_stage_ = static_cast<VkPipelineStageFlagBits>(stage);
        return *this;
    }

    [[nodiscard]] auto submit(fence& fence) noexcept -> std::expected<void, result> {
        return submit(&fence.get());
    }

    [[nodiscard]] auto submit() noexcept -> std::expected<void, result> { return submit(nullptr); }

  private:
    [[nodiscard]] auto submit(raw::fence* fence) noexcept -> std::expected<void, result> {
        auto wait_stage          = static_cast<std::uint32_t>(wait_stage_);
        info_.pWaitDstStageMask  = &wait_stage;
        auto* p_cmd_buffer       = static_cast<raw::command_buffer*>(nullptr);
        auto* p_wait_semaphore   = static_cast<raw::semaphore*>(nullptr);
        auto* p_signal_semaphore = static_cast<raw::semaphore*>(nullptr);

        if (cmd_buffer_) {
            p_cmd_buffer             = &*cmd_buffer_;
            info_.commandBufferCount = 1;
            info_.pCommandBuffers    = &p_cmd_buffer;
        }
        if (wait_) {
            p_wait_semaphore         = &*wait_;
            info_.waitSemaphoreCount = 1;
            info_.pWaitSemaphores    = &p_wait_semaphore;
        }
        if (signal_) {
            p_signal_semaphore         = &*signal_;
            info_.signalSemaphoreCount = 1;
            info_.pSignalSemaphores    = &p_signal_semaphore;
        }

        return to_expected(vkQueueSubmit(&queue_.get(), 1, &info_, fence));
    }

    VkSubmitInfo                        info_{};
    std::optional<raw::command_buffer&> cmd_buffer_;
    std::optional<raw::semaphore&>      wait_;
    std::optional<raw::semaphore&>      signal_;
    VkPipelineStageFlagBits             wait_stage_{};
    std::reference_wrapper<raw::queue>  queue_;
};
}  // namespace hgn