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
#include <limits>

#include <vulkan/vulkan.h>

#include "hgn/enums.hpp"
#include "hgn/raii/sync.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class semaphore final {
  public:
    semaphore(raw::semaphore& raw, raw::device& dev) noexcept : raw_{raw, dev} {}

    [[nodiscard]] auto get() noexcept -> raw::semaphore& { return raw_; }

  private:
    raii::semaphore raw_;
};

class fence final {
  public:
    fence(raw::fence& raw, raw::device& dev) noexcept : raw_{raw, dev} {}

    [[nodiscard]] auto wait() noexcept -> std::expected<void, result> {
        auto* ptr = &get();
        return to_expected(vkWaitForFences(
            &raw_.init_device(), 1, &ptr, VK_TRUE, std::numeric_limits<std::uint32_t>::max()
        ));
    }

    [[nodiscard]] auto reset() noexcept -> std::expected<void, result> {
        auto* ptr = &get();
        return to_expected(vkResetFences(&raw_.init_device(), 1, &ptr));
    }

    [[nodiscard]] auto get() noexcept -> raw::fence& { return raw_; }

  private:
    raii::fence raw_;
};
}  // namespace hgn