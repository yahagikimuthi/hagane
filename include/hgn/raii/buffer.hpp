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

#include <functional>
#include <memory>

#include <vulkan/vulkan.h>

#include "hgn/raw/raw.hpp"

namespace hgn::raii {
class buffer final {
    class deleter final {
      public:
        deleter(raw::allocator& allocator, raw::allocation& allocation) noexcept
            : allocator_{std::ref(allocator)}, allocation_{std::ref(allocation)} {}

        void operator()(raw::buffer* ptr) noexcept {
            vmaDestroyBuffer(&allocator_.get(), ptr, &allocation_.get());
        }

        [[nodiscard]] auto allocator() noexcept -> raw::allocator& { return allocator_; }
        [[nodiscard]] auto allocation() noexcept -> raw::allocation& { return allocation_; }

      private:
        std::reference_wrapper<raw::allocator>  allocator_;
        std::reference_wrapper<raw::allocation> allocation_;
    };

  public:
    buffer(raw::buffer& raw, raw::allocator& allocator, raw::allocation& alloc) noexcept
        : raw_{&raw, {allocator, alloc}} {}

    buffer(const buffer&) noexcept                    = delete;
    auto operator=(const buffer&) noexcept -> buffer& = delete;
    buffer(buffer&&) noexcept                         = default;
    auto operator=(buffer&&) & noexcept -> buffer&    = default;
    auto operator=(buffer&&) && noexcept -> buffer&   = delete;
    ~buffer() noexcept                                = default;

    [[nodiscard]] auto get() noexcept -> raw::buffer& { return *raw_; }

    [[nodiscard]] operator raw::buffer&() noexcept { return get(); }

    [[nodiscard]] auto init_allocator() noexcept -> raw::allocator& {
        return raw_.get_deleter().allocator();
    }
    [[nodiscard]] auto init_allocation() noexcept -> raw::allocation& {
        return raw_.get_deleter().allocation();
    }

  private:
    std::unique_ptr<raw::buffer, deleter> raw_;
};
}  // namespace hgn::raii