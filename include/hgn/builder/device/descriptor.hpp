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
#include <vector>

#include <vulkan/vulkan.h>

#include "hgn/descriptor.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class descriptor_set_layout_creator;
class descriptor_set_layout_binding_pusher final {
  public:
    descriptor_set_layout_binding_pusher(
        descriptor_set_layout_creator&             creator,
        const std::uint32_t                        binding,
        std::vector<VkDescriptorSetLayoutBinding>& vec
    )
        : creator_{std::ref(creator)}, vec_{std::ref(vec)} {
        binding_.binding         = binding;
        binding_.descriptorCount = 1;
    }

    auto type(const descriptor_type type) noexcept -> descriptor_set_layout_binding_pusher& {
        binding_.descriptorType = static_cast<VkDescriptorType>(type);
        return *this;
    }

    auto shader_stage(const shader_stage_flag_bits bit
    ) noexcept -> descriptor_set_layout_binding_pusher& {
        binding_.stageFlags = static_cast<VkShaderStageFlagBits>(bit);
        return *this;
    }

    auto push() noexcept -> descriptor_set_layout_creator& {
        auto& vec = vec_.get();
        vec.emplace_back(binding_);
        return creator_;
    }

  private:
    VkDescriptorSetLayoutBinding                                      binding_{};
    std::reference_wrapper<descriptor_set_layout_creator>             creator_;
    std::reference_wrapper<std::vector<VkDescriptorSetLayoutBinding>> vec_;
};

class descriptor_set_layout_creator final {
  public:
    explicit descriptor_set_layout_creator(raw::device& dev) noexcept : dev_{std::ref(dev)} {
        info_.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    }

    [[nodiscard]] auto push_binding(const std::uint32_t binding
    ) noexcept -> descriptor_set_layout_binding_pusher {
        return {*this, binding, bindings_};
    }

    [[nodiscard]] auto create() noexcept -> std::expected<descriptor_set_layout, result> {
        info_.bindingCount = static_cast<std::uint32_t>(bindings_.size());
        info_.pBindings    = bindings_.data();

        auto* raw = static_cast<raw::descriptor_set_layout*>(nullptr);
        return to_expected(vkCreateDescriptorSetLayout(&dev_.get(), &info_, nullptr, &raw))
            .transform([&]() noexcept -> descriptor_set_layout {
                return descriptor_set_layout{*raw, dev_.get()};
            });
    }

  private:
    VkDescriptorSetLayoutCreateInfo           info_{};
    std::vector<VkDescriptorSetLayoutBinding> bindings_;
    std::reference_wrapper<raw::device>       dev_;
};
}  // namespace hgn