#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <ranges>
#include <span>
#include <vector>

#include <hgn/third_parties/vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include "hgn/raii/buffer.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class buffer final {
  public:
    buffer(
        raw::buffer&         raw,
        raw::allocator&      allocator,
        raw::allocation&     alloc,
        std::span<std::byte> data
    ) noexcept
        : raw_{raw, allocator, alloc}, data_{data} {}

    [[nodiscard]] auto size() const noexcept -> std::uint64_t { return data_.size(); }

    template <typename T>
    void cpy(const T& data) noexcept {
        cpy(std::as_bytes(std::span<const T>{data}));
    }

    template <std::ranges::contiguous_range R>
    void cpy(const R& range) noexcept {
        cpy(std::as_bytes(std::span<const std::ranges::range_value_t<R>>{range}));
    }

    void reset() noexcept { current_idx_ = 0; }

    template <typename T>
    [[nodiscard]] auto to() const noexcept -> std::vector<T> {
        const auto n = data_.size() / sizeof(T);
        auto       v = std::vector<T>(n);
        std::memcpy(v.data(), data_.data(), sizeof(T) * n);
        return v;
    }

    [[nodiscard]] auto get() noexcept -> raw::buffer& { return raw_; }

  private:
    void cpy(const std::span<const std::byte> data) noexcept {
        assert(not data_.empty());
        assert(current_idx_ < data_.size());
        std::memcpy(&data_[current_idx_], data.data(), data.size());
        current_idx_ += data.size();
    }

    raii::buffer         raw_;
    std::span<std::byte> data_;
    std::size_t          current_idx_{};
};
}  // namespace hgn