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

#include "hgn/builder/device/pipeline_layout.hpp"

#include <cstdint>
#include <expected>
#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/descriptor.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
pipeline_layout_creator::pipeline_layout_creator(raw::device& dev) noexcept : dev_{std::ref(dev)} {
    info_.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
}

auto pipeline_layout_creator::add_layout(descriptor_set_layout& layout
) -> pipeline_layout_creator& {
    layouts_.emplace_back(&layout.get());
    return *this;
}

auto pipeline_layout_creator::push_constant_range(
    const std::uint32_t size, const shader_stage_flag_bits stage_flags
) noexcept -> pipeline_layout_creator& {
    push_.size       = size;
    push_.stageFlags = static_cast<VkShaderStageFlagBits>(stage_flags);
    return *this;
}

auto pipeline_layout_creator::create() noexcept -> std::expected<pipeline_layout, result> {
    info_.setLayoutCount = static_cast<std::uint32_t>(layouts_.size());
    info_.pSetLayouts    = layouts_.data();

    if (push_.size != 0) {
        info_.pushConstantRangeCount = 1;
        info_.pPushConstantRanges    = &push_;
    }

    auto* raw = static_cast<raw::pipeline_layout*>(nullptr);
    return to_expected(vkCreatePipelineLayout(&dev_.get(), &info_, nullptr, &raw))
        .transform([&]() noexcept -> pipeline_layout { return {*raw, dev_}; });
}
}  // namespace hgn