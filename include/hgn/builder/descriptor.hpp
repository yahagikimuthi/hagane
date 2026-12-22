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

#include <cstdint>
#include <deque>
#include <functional>
#include <vector>

#include <vulkan/vulkan.h>

#include "hgn/buffer.hpp"
#include "hgn/enums.hpp"
#include "hgn/image.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class descriptor_set_updator;
class descriptor_set_writer final {
  public:
    descriptor_set_writer(
        descriptor_set_updator&            writer,
        std::vector<VkWriteDescriptorSet>& vec,
        VkDescriptorBufferInfo&            buffer_info,
        VkDescriptorImageInfo&             image_info,
        const std::uint32_t                binding,
        raw::descriptor_set&               set
    )
        : vec_{std::ref(vec)},
          buffer_info_{std::ref(buffer_info)},
          image_info_{std::ref(image_info)},
          writer_{std::ref(writer)} {
        write_.sType           = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write_.dstSet          = &set;
        write_.dstArrayElement = 0;
        write_.descriptorCount = 1;
        write_.dstBinding      = binding;

        buffer_info_.get().offset = 0;

        image_info_.get().imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    }

    auto buffer(buffer& buffer) noexcept -> descriptor_set_writer& {
        buffer_info_.get().buffer = &buffer.get();
        buffer_info_.get().range  = buffer.size();
        return *this;
    }

    auto type(const descriptor_type type) noexcept -> descriptor_set_writer& {
        write_.descriptorType = static_cast<VkDescriptorType>(type);
        return *this;
    }

    auto image(image_view& view) noexcept -> descriptor_set_writer& {
        image_info_.get().imageView   = &view.get();
        image_info_.get().imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        return *this;
    }

    auto sampler(sampler& sampler) noexcept -> descriptor_set_writer& {
        image_info_.get().sampler = &sampler.get();
        return *this;
    }

    auto push() noexcept -> descriptor_set_updator& {
        if (buffer_info_.get().buffer != nullptr) write_.pBufferInfo = &buffer_info_.get();
        if (image_info_.get().imageView != nullptr or image_info_.get().sampler != nullptr)
            write_.pImageInfo = &image_info_.get();

        auto& vec = vec_.get();

        vec.emplace_back(write_);
        return writer_;
    }

  private:
    VkWriteDescriptorSet                                      write_{};
    std::reference_wrapper<std::vector<VkWriteDescriptorSet>> vec_;
    std::reference_wrapper<VkDescriptorBufferInfo>            buffer_info_;
    std::reference_wrapper<VkDescriptorImageInfo>             image_info_;
    std::reference_wrapper<descriptor_set_updator>            writer_;
};

class descriptor_set_updator final {
  public:
    descriptor_set_updator(raw::descriptor_set& set, raw::device& dev) noexcept
        : set_{std::ref(set)}, dev_{std::ref(dev)} {}

    [[nodiscard]] auto push_binding(const std::uint32_t binding) noexcept -> descriptor_set_writer {
        return {
            *this, writes_, buffer_infos_.emplace_back(), image_infos_.emplace_back(), binding, set_
        };
    }

    void update() noexcept {
        vkUpdateDescriptorSets(
            &dev_.get(), static_cast<std::uint32_t>(writes_.size()), writes_.data(), 0, nullptr
        );
    }

  private:
    std::vector<VkWriteDescriptorSet>           writes_;
    std::deque<VkDescriptorBufferInfo>          buffer_infos_;
    std::deque<VkDescriptorImageInfo>           image_infos_;
    std::reference_wrapper<raw::descriptor_set> set_;
    std::reference_wrapper<raw::device>         dev_;
};
}  // namespace hgn