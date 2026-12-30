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

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <ranges>
#include <span>
#include <type_traits>
#include <vector>

#include <hgn/third_parties/vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include "hgn/raii/buffer.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class buffer final {
  public:
    buffer(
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

    [[nodiscard]] auto size() const noexcept -> std::uint64_t { return info_.size; }

    template <typename T>
        requires std::is_trivially_copyable_v<T>
    void cpy(const T& data) noexcept {
        cpy_impl(std::as_bytes(std::span<const T>{data}));
    }

    template <std::ranges::contiguous_range R>
        requires std::is_trivially_copyable_v<std::ranges::range_value_t<R>>
    void ranged_cpy(const R& range) noexcept {
        cpy_impl(std::as_bytes(std::span<const std::ranges::range_value_t<R>>{range}));
    }

    void reset() noexcept { current_ = 0; }

    template <typename T>
        requires std::is_trivially_copyable_v<T>
    [[nodiscard]] auto paste() noexcept -> T {
        assert(not data_.empty());
        auto* out_ptr = static_cast<std::remove_cvref_t<T*>>(nullptr);
        std::memcpy(out_ptr, data_.data(), (data_.size() / sizeof(T)) * sizeof(T));
        return *out_ptr;
    }

    template <typename T, template <typename...> typename Container = std::vector>
        requires std::is_default_constructible_v<T> and std::is_trivially_copyable_v<T> and
                     std::ranges::input_range<Container<T>>
    [[nodiscard]] auto ranged_paste() noexcept -> Container<T> {
        assert(not data_.empty());

        const auto value_count = data_.size() / sizeof(T);
        auto       v           = std::vector<T>(value_count);

        std::memcpy(v.data(), data_.data(), value_count * sizeof(T));
        return std::move(v) | std::ranges::to<Container<T>>();
    }

    [[nodiscard]] auto get() noexcept -> raw::buffer& { return raw_; }

  private:
    void cpy_impl(const std::span<const std::byte> data) noexcept {
        assert(not data_.empty());
        assert(not data.empty());
        std::memcpy(&data_[current_], data.data(), data.size());
        current_ += data.size();
    }

    raii::buffer         raw_;
    std::span<std::byte> data_;
    std::size_t          current_{};
    VmaAllocationInfo    info_;
};
}  // namespace hgn