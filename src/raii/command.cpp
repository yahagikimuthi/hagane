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

#include "hgn/raii/command.hpp"

#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/raw/raw.hpp"

namespace hgn::raii {
allocator::allocator(raw::allocator& raw) noexcept : raw_{&raw} {}

[[nodiscard]] auto allocator::get() noexcept -> raw::allocator& {
    return *raw_;
}

[[nodiscard]] allocator::operator raw::allocator&() noexcept {
    return get();
}

command_pool::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void command_pool::deleter::operator()(raw::command_pool* ptr) noexcept {
    vkDestroyCommandPool(&dev_.get(), ptr, nullptr);
}

[[nodiscard]] auto command_pool::deleter::device() noexcept -> raw::device& {
    return dev_;
}

command_pool::command_pool(raw::command_pool& raw, raw::device& dev) noexcept
    : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto command_pool::get() noexcept -> raw::command_pool& {
    return *raw_;
}

[[nodiscard]] command_pool::operator raw::command_pool&() noexcept {
    return get();
}

[[nodiscard]] auto command_pool::init_device() noexcept -> raw::device& {
    return raw_.get_deleter().device();
}
}  // namespace hgn::raii