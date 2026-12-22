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
#include <expected>
#include <functional>
#include <vector>

#include <vulkan/vulkan.h>

#include "hgn/descriptor_pool.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class descriptor_pool_creator final {
  public:
    explicit descriptor_pool_creator(raw::device& dev) noexcept : dev_{std::ref(dev)} {
        info_.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    }

    [[nodiscard]] auto push_type(const descriptor_type type, const std::uint32_t count) noexcept
        -> descriptor_pool_creator& {
        sizes_.emplace_back(static_cast<VkDescriptorType>(type), count);
        return *this;
    }

    [[nodiscard]] auto max_sets(const std::uint32_t n) noexcept -> descriptor_pool_creator& {
        info_.maxSets = n;
        return *this;
    }

    [[nodiscard]] auto create() noexcept -> std::expected<descriptor_pool, result> {
        info_.poolSizeCount = static_cast<std::uint32_t>(sizes_.size());
        info_.pPoolSizes    = sizes_.data();

        auto* raw = static_cast<raw::descriptor_pool*>(nullptr);
        return to_expected(vkCreateDescriptorPool(&dev_.get(), &info_, nullptr, &raw))
            .transform([&]() noexcept -> descriptor_pool { return {*raw, dev_}; });
    }

  private:
    VkDescriptorPoolCreateInfo          info_{};
    std::vector<VkDescriptorPoolSize>   sizes_;
    std::reference_wrapper<raw::device> dev_;
};
}  // namespace hgn