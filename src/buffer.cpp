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

#include "hgn/buffer.hpp"

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <span>

#include <hgn/third_parties/vk_mem_alloc.h>

#include "hgn/raw/raw.hpp"

namespace hgn {
buffer::buffer(
    raw::buffer&             raw,
    raw::allocator&          allocator,
    raw::allocation&         alloc,
    const VmaAllocationInfo& info
) noexcept
    : raw_{raw, allocator, alloc},
      data_{[&]() noexcept -> std::span<std::byte> {
          auto* ptr = static_cast<std::byte*>(info.pMappedData);

          if (ptr == nullptr) return {};

          std::uninitialized_default_construct_n(ptr, info.size);
          return {ptr, info.size};
      }()},
      info_{info} {}

[[nodiscard]] auto buffer::size() const noexcept -> std::uint64_t {
    return info_.size;
}

void buffer::reset() noexcept {
    current_ = 0;
}

[[nodiscard]] auto buffer::get() noexcept -> raw::buffer& {
    return raw_;
}

void buffer::cpy_impl(const std::span<const std::byte> data) noexcept {
    assert(not data_.empty());
    assert(not data.empty());
    std::memcpy(&data_[current_], data.data(), data.size());
    current_ += data.size();
}
}  // namespace hgn