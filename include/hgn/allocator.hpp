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

#include <vulkan/vulkan.h>

#include "hgn/builder/allocator/buffer.hpp"
#include "hgn/builder/allocator/image.hpp"
#include "hgn/raii/command.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class allocator final {
  public:
    explicit allocator(raw::allocator& raw) noexcept : raw_{raw} {}

    [[nodiscard]] auto get_buffer_creator() noexcept -> buffer_creator {
        return buffer_creator{get()};
    }

    [[nodiscard]] auto get_image_creator() noexcept -> image_creator {
        return image_creator{get()};
    }

    [[nodiscard]] auto get() noexcept -> raw::allocator& { return raw_; }

  private:
    raii::allocator raw_;
};
}  // namespace hgn