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
        raw::buffer&     raw,
        raw::allocator&  allocator,
        raw::allocation& alloc,
        std::byte*       ptr,
        std::uint64_t    size
    ) noexcept
        : raw_{raw, allocator, alloc}, ptr_{ptr}, size_{size} {}

    [[nodiscard]] auto size() const noexcept -> std::uint64_t { return size_; }

    template <typename T>
    void cpy(const T& data) noexcept {
        cpy(std::as_bytes(std::span<const T>{data}));
    }

    template <std::ranges::contiguous_range R>
    void cpy(const R& range) noexcept {
        cpy(std::as_bytes(std::span<const std::ranges::range_value_t<R>>{range}));
    }

    void reset() noexcept { current_ = ptr_; }

    template <typename T>
    [[nodiscard]] auto to() noexcept -> T {
        assert(ptr_ != nullptr);
        auto* out_ptr = static_cast<std::remove_cvref_t<T*>>(nullptr);
        std::memcpy(out_ptr, ptr_, (size_ / sizeof(T)) * sizeof(T));
        return *out_ptr;
    }

    template <std::ranges::input_range R>
        requires std::is_default_constructible_v<std::ranges::range_value_t<R>>
    [[nodiscard]] auto to() noexcept -> R {
        assert(ptr_ != nullptr);

        using T                = std::remove_cvref_t<std::ranges::range_value_t<R>>;
        const auto value_count = size_ / sizeof(T);
        auto       v           = std::vector<T>(value_count);

        std::memcpy(v.data(), ptr_, value_count * sizeof(T));
        return std::move(v) | std::ranges::to<R>();
    }

    [[nodiscard]] auto get() noexcept -> raw::buffer& { return raw_; }

  private:
    void cpy(const std::span<const std::byte> data) noexcept {
        assert(ptr_ != nullptr);
        assert(not data.empty());
        std::memcpy(current_, data.data(), data.size());
        current_ += data.size();
    }

    // std::spanを用いることも検討しましたが、リリースビルドでは構築時に
    // [ptr, ptr + count]の範囲がダングリングで無い、というアサーションに引っかかるので
    // 生ポインタを用いいるものとします。
    raii::buffer  raw_;
    std::byte*    ptr_;
    std::byte*    current_{ptr_};
    std::uint64_t size_;
};
}  // namespace hgn