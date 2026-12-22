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

#include <expected>

#include "hgn/descriptor.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class descriptor_pool final {
  public:
    descriptor_pool(raw::descriptor_pool& raw, raw::device& dev) noexcept : raw_{raw, dev} {}

    [[nodiscard]] auto get() noexcept -> raw::descriptor_pool& { return raw_; }

    [[nodiscard]] auto get_descriptor_set(descriptor_set_layout& layout
    ) noexcept -> std::expected<descriptor_set, result> {
        auto info           = VkDescriptorSetAllocateInfo{};
        info.sType          = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        info.descriptorPool = &get();

        auto* ptr               = &layout.get();
        info.descriptorSetCount = 1;
        info.pSetLayouts        = &ptr;

        auto* raw = static_cast<raw::descriptor_set*>(nullptr);
        return to_expected(vkAllocateDescriptorSets(&raw_.init_device(), &info, &raw))
            .transform([&]() noexcept -> descriptor_set {
                return descriptor_set{*raw, raw_.init_device()};
            });
    }

  private:
    raii::descriptor_pool raw_;
};
}  // namespace hgn