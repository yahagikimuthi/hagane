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

#include "hgn/raii/buffer.hpp"

#include <functional>

#include <hgn/third_parties/vk_mem_alloc.h>

#include "hgn/raw/raw.hpp"

namespace hgn::raii {
buffer::deleter::deleter(raw::allocator& allocator, raw::allocation& allocation) noexcept
    : allocator_{std::ref(allocator)}, allocation_{std::ref(allocation)} {}

void buffer::deleter::operator()(raw::buffer* ptr) noexcept {
    vmaDestroyBuffer(&allocator_.get(), ptr, &allocation_.get());
}

[[nodiscard]] auto buffer::deleter::allocator() noexcept -> raw::allocator& {
    return allocator_;
}

[[nodiscard]] auto buffer::deleter::allocation() noexcept -> raw::allocation& {
    return allocation_;
}

buffer::buffer(raw::buffer& raw, raw::allocator& allocator, raw::allocation& allocation) noexcept
    : raw_{&raw, {allocator, allocation}} {}

[[nodiscard]] auto buffer::get() noexcept -> raw::buffer& {
    return *raw_;
}

[[nodiscard]] buffer::operator raw::buffer&() noexcept {
    return get();
}

[[nodiscard]] auto buffer::init_allocator() noexcept -> raw::allocator& {
    return raw_.get_deleter().allocator();
}

[[nodiscard]] auto buffer::init_allocation() noexcept -> raw::allocation& {
    return raw_.get_deleter().allocation();
}
}  // namespace hgn::raii