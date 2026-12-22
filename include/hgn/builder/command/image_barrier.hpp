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

#include <cassert>
#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/enums.hpp"
#include "hgn/image.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class image_barrier_executor final {
  public:
    explicit image_barrier_executor(raw::command_buffer& buffer) noexcept : cmd_{std::ref(buffer)} {
        info_.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;

        // キューファミリー間の所有権行こうを行う場合の移行元のインデックスを指定
        info_.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        // 移行先のインデックス。なお、同じキューファミリ内で処理するならIGNOREDを指定
        info_.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        // 例えば、Transferで読み込んだ画像をGraphicsに移行するときに使う

        // 画像に対し、どのミップマップレベル、どのレイヤー、どのカラー深度アスペクト
        // に対してバリアを適用するかを指定する
        info_.subresourceRange.baseMipLevel = 0;  // 基準ミップマップ(元画像サイズは0)
        info_.subresourceRange.levelCount = 1;    // ミップマップレベルの指定
        info_.subresourceRange.baseArrayLayer = 0;  // 画像が配列なら開始インデックスを指定
        info_.subresourceRange.layerCount = 1;  // いくつのレイヤーを対象にするかを指定
    }

    auto layout(const image_layout olds, const image_layout news) noexcept
        -> image_barrier_executor& {
        info_.oldLayout = static_cast<VkImageLayout>(olds);
        info_.newLayout = static_cast<VkImageLayout>(news);
        return *this;
    }

    auto aspect_mask(const image_aspect_flag_bits aspect) noexcept -> image_barrier_executor& {
        info_.subresourceRange.aspectMask = static_cast<VkImageAspectFlagBits>(aspect);
        return *this;
    }

    auto image(borrowed_image img) noexcept -> image_barrier_executor& {
        info_.image = &img.get();
        return *this;
    }

    auto access_mask(const access_flag_bits src, const access_flag_bits dst) noexcept
        -> image_barrier_executor& {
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
            0,
            nullptr,
            1,
            &info_
        );
    }

  private:
    VkImageMemoryBarrier                        info_{};
    std::reference_wrapper<raw::command_buffer> cmd_;
};
}  // namespace hgn