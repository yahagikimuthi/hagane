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
    explicit present_executor(raw::queue& queue) noexcept : queue_{std::ref(queue)} {
        info_.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    }

    auto swapchain(swapchain_khr& swapchain) noexcept -> present_executor& {
        swapchain_ = &swapchain.get();
        return *this;
    }

    auto wait_semaphore(semaphore& semaphore) noexcept -> present_executor& {
        wait_semaphore_ = &semaphore.get();
        return *this;
    }

    auto image_index(const std::uint32_t index) noexcept -> present_executor& {
        image_index_ = index;
        return *this;
    }

    auto present() noexcept -> std::expected<void, result> {
        if (swapchain_ != nullptr) {
            info_.pSwapchains    = &swapchain_;
            info_.swapchainCount = 1;
        }
        if (wait_semaphore_ != nullptr) {
            info_.pWaitSemaphores    = &wait_semaphore_;
            info_.waitSemaphoreCount = 1;
        }

        info_.pImageIndices = &image_index_;

        return to_expected(vkQueuePresentKHR(&queue_.get(), &info_));
    }

  private:
    VkPresentInfoKHR                   info_{};
    std::uint32_t                      image_index_{};
    raw::swapchain_khr*                swapchain_{};
    raw::semaphore*                    wait_semaphore_{};
    std::reference_wrapper<raw::queue> queue_;
};

class submitter final {
  public:
    explicit submitter(raw::queue& queue) noexcept : queue_{std::ref(queue)} {
        info_.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    }

    auto command_buffer(command_buffer& buffer) noexcept -> submitter& {
        cmd_ = &buffer.get();
        return *this;
    }

    auto wait_semaphore(semaphore& wait) noexcept -> submitter& {
        wait_ = &wait.get();
        return *this;
    }

    auto signal_semaphore(semaphore& signal) noexcept -> submitter& {
        signal_ = &signal.get();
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
        auto wait_stage         = static_cast<std::uint32_t>(wait_stage_);
        info_.pWaitDstStageMask = &wait_stage;
        if (cmd_ != nullptr) {
            info_.commandBufferCount = 1;
            info_.pCommandBuffers    = &cmd_;
        }
        if (wait_ != nullptr) {
            info_.waitSemaphoreCount = 1;
            info_.pWaitSemaphores    = &wait_;
        }
        if (signal_ != nullptr) {
            info_.signalSemaphoreCount = 1;
            info_.pSignalSemaphores    = &signal_;
        }

        return to_expected(vkQueueSubmit(&queue_.get(), 1, &info_, fence));
    }

    VkSubmitInfo                       info_{};
    raw::command_buffer*               cmd_{};
    raw::semaphore*                    wait_{};
    raw::semaphore*                    signal_{};
    VkPipelineStageFlagBits            wait_stage_{};
    std::reference_wrapper<raw::queue> queue_;
};
}  // namespace hgn