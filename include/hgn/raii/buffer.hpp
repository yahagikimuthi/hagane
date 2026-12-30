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

#include <functional>
#include <memory>

#include <vulkan/vulkan.h>

#include "hgn/raw/raw.hpp"

namespace hgn::raii {
class buffer final {
    class deleter final {
      public:
        deleter(raw::allocator& allocator, raw::allocation& allocation) noexcept;

        void operator()(raw::buffer* ptr) noexcept;

        [[nodiscard]] auto allocator() noexcept -> raw::allocator&;
        [[nodiscard]] auto allocation() noexcept -> raw::allocation&;

      private:
        std::reference_wrapper<raw::allocator>  allocator_;
        std::reference_wrapper<raw::allocation> allocation_;
    };

  public:
    buffer(raw::buffer& raw, raw::allocator& allocator, raw::allocation& allocation) noexcept;

    buffer(const buffer&) noexcept                    = delete;
    auto operator=(const buffer&) noexcept -> buffer& = delete;
    buffer(buffer&&) noexcept                         = default;
    auto operator=(buffer&&) & noexcept -> buffer&    = default;
    auto operator=(buffer&&) && noexcept -> buffer&   = delete;
    ~buffer() noexcept                                = default;

    [[nodiscard]] auto get() noexcept -> raw::buffer&;

    [[nodiscard]] operator raw::buffer&() noexcept;

    [[nodiscard]] auto init_allocator() noexcept -> raw::allocator&;

    [[nodiscard]] auto init_allocation() noexcept -> raw::allocation&;

  private:
    std::unique_ptr<raw::buffer, deleter> raw_;
};
}  // namespace hgn::raii