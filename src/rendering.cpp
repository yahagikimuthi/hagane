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

#include "hgn/rendering.hpp"

#include "hgn/raw/raw.hpp"

namespace hgn {
pipeline_layout::pipeline_layout(raw::pipeline_layout& raw, raw::device& dev) noexcept
    : raw_{raw, dev} {}

[[nodiscard]] auto pipeline_layout::get() noexcept -> raw::pipeline_layout& {
    return raw_;
}

shader_module::shader_module(raw::shader_module& raw, raw::device& dev) noexcept : raw_{raw, dev} {}

[[nodiscard]] auto shader_module::get() noexcept -> raw::shader_module& {
    return raw_;
}

graphics_pipeline::graphics_pipeline(raw::pipeline& raw, raw::device& dev) noexcept
    : raw_{raw, dev} {}

[[nodiscard]] auto graphics_pipeline::get() noexcept -> raw::pipeline& {
    return raw_;
}
}  // namespace hgn