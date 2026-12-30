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

#include <expected>

#include "hgn/descriptor.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class descriptor_pool final {
  public:
    descriptor_pool(raw::descriptor_pool& raw, raw::device& dev) noexcept;

    [[nodiscard]] auto get() noexcept -> raw::descriptor_pool&;

    [[nodiscard]] auto get_descriptor_set(descriptor_set_layout& layout
    ) noexcept -> std::expected<descriptor_set, result>;

  private:
    raii::descriptor_pool raw_;
};
}  // namespace hgn