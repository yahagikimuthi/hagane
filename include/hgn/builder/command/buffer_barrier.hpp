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

#include <functional>

#include "hgn/buffer.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class buffer_barrier_executor final {
  public:
    explicit buffer_barrier_executor(raw::command_buffer& cmd) noexcept : cmd_{std::ref(cmd)} {
        info_.sType  = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
        info_.offset = 0;
        info_.size   = VK_WHOLE_SIZE;

        info_.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        info_.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    }

    auto buffer(buffer& buffer) noexcept -> buffer_barrier_executor& {
        info_.buffer = &buffer.get();
        return *this;
    }

    auto access_mask(const access_flag_bits src, const access_flag_bits dst) noexcept
        -> buffer_barrier_executor& {
        info_.srcAccessMask = static_cast<VkAccessFlagBits>(src);
        info_.dstAccessMask = static_cast<VkAccessFlagBits>(dst);
        return *this;
    }

    void barrier(const pipeline_stage_flag_bits src, const pipeline_stage_flag_bits dst) noexcept {
        vkCmdPipelineBarrier(
            &cmd_.get(),
            static_cast<VkPipelineStageFlagBits>(src),
            static_cast<VkPipelineStageFlagBits>(dst),
            0,
            0,
            nullptr,
            1,
            &info_,
            0,
            nullptr
        );
    }

  private:
    VkBufferMemoryBarrier                       info_{};
    std::reference_wrapper<raw::command_buffer> cmd_;
};
}  // namespace hgn