#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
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
        raw::buffer&         raw,
        raw::allocator&      allocator,
        raw::allocation&     alloc,
        std::span<std::byte> data
    ) noexcept
        : raw_{raw, allocator, alloc}, data_{data} {}

    [[nodiscard]] auto size() noexcept -> std::uint64_t { return get_allocation_info().size; }

    template <typename T>
    void cpy(const T& data) noexcept {
        cpy(std::as_bytes(std::span<const T>{data}));
    }

    template <std::ranges::contiguous_range R>
    void cpy(const R& range) noexcept {
        cpy(std::as_bytes(std::span<const std::ranges::range_value_t<R>>{range}));
    }

    void reset() noexcept { current_ = 0; }

    template <typename T>
    [[nodiscard]] auto paste() noexcept -> T {
        assert(not data_.empty());
        auto* out_ptr = static_cast<std::remove_cvref_t<T*>>(nullptr);
        std::memcpy(out_ptr, data_.data(), (data_.size() / sizeof(T)) * sizeof(T));
        return *out_ptr;
    }

    template <std::ranges::input_range R>
        requires std::is_default_constructible_v<std::ranges::range_value_t<R>>
    [[nodiscard]] auto paste() noexcept -> R {
        assert(not data_.empty());

        using T                = std::remove_cvref_t<std::ranges::range_value_t<R>>;
        const auto value_count = data_.size() / sizeof(T);
        auto       v           = std::vector<T>(value_count);

        std::memcpy(v.data(), data_.data(), value_count * sizeof(T));
        return std::move(v) | std::ranges::to<R>();
    }

    [[nodiscard]] auto get() noexcept -> raw::buffer& { return raw_; }

  private:
    void cpy(const std::span<const std::byte> data) noexcept {
        assert(not data_.empty());
        assert(not data.empty());
        std::memcpy(&data_[current_], data.data(), data.size());
        current_ += data.size();
    }

    [[nodiscard]] auto get_allocation_info() noexcept -> VmaAllocationInfo {
        auto info = VmaAllocationInfo{};
        vmaGetAllocationInfo(&raw_.init_allocator(), &raw_.init_allocation(), &info);
        return info;
    }

    raii::buffer         raw_;
    std::span<std::byte> data_;
    std::size_t          current_{};
};
}  // namespace hgn