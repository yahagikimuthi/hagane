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
#include <memory>

#include <hgn/third_parties/vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include "hgn/buffer.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class buffer_creator final {
  public:
    explicit buffer_creator(raw::allocator& allocator) noexcept;

    auto flags(const allocation_create_flag_bits flag) noexcept -> buffer_creator&;

    auto size(const std::uint64_t size) noexcept -> buffer_creator&;

    auto usage(const buffer_usage_flag_bits usage_bit) noexcept -> buffer_creator&;

    auto memory_usage(const memory_usage usage) noexcept -> buffer_creator&;

    [[nodiscard]] auto create() -> std::expected<buffer, result>;

  private:
    VkBufferCreateInfo                     info_{};
    VmaAllocationCreateInfo                alloc_creation_{};
    std::reference_wrapper<raw::allocator> allocator_;
};
}  // namespace hgn