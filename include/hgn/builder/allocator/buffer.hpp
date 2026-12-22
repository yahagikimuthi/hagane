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
#include <memory>

#include <hgn/third_parties/vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include "hgn/buffer.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class buffer_creator final {
  public:
    explicit buffer_creator(raw::allocator& allocator) noexcept : allocator_{std::ref(allocator)} {
        info_.sType       = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        info_.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        info_.usage       = VMA_MEMORY_USAGE_AUTO;
    }

    auto flags(const allocation_create_flag_bits flag) noexcept -> buffer_creator& {
        alloc_creation_.flags = static_cast<VmaAllocationCreateFlagBits>(flag);
        return *this;
    }

    auto size(const std::uint64_t size) noexcept -> buffer_creator& {
        info_.size = size;
        return *this;
    }

    auto usage(const buffer_usage_flag_bits usage_bit) noexcept -> buffer_creator& {
        info_.usage = static_cast<VkBufferUsageFlagBits>(usage_bit);
        return *this;
    }

    auto memory_usage(const memory_usage usage) noexcept -> buffer_creator& {
        alloc_creation_.usage = static_cast<VmaMemoryUsage>(usage);
        return *this;
    }

    [[nodiscard]] auto create() noexcept -> std::expected<buffer, result> {
        auto* raw            = static_cast<raw::buffer*>(nullptr);
        auto* raw_allocation = static_cast<raw::allocation*>(nullptr);
        auto  alloc_info     = VmaAllocationInfo{};
        return to_expected(vmaCreateBuffer(
                               &allocator_.get(),
                               &info_,
                               &alloc_creation_,
                               &raw,
                               &raw_allocation,
                               &alloc_info
                           ))
            .transform([&]() noexcept -> buffer {
                auto* byte = static_cast<std::byte*>(alloc_info.pMappedData);

                if (byte != nullptr) {
                    std::uninitialized_default_construct_n(
                        static_cast<std::byte*>(alloc_info.pMappedData), alloc_info.size
                    );
                    return {*raw, allocator_.get(), *raw_allocation, {byte, alloc_info.size}};
                }

                return {*raw, allocator_.get(), *raw_allocation, {}};
            });
    }

  private:
    VkBufferCreateInfo                     info_{};
    VmaAllocationCreateInfo                alloc_creation_{};
    std::reference_wrapper<raw::allocator> allocator_;
};
}  // namespace hgn