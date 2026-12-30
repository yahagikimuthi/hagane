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

#include "hgn/raii/hardware.hpp"

#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/raw/raw.hpp"

namespace hgn::raii {
instance::instance(raw::instance& raw) noexcept : raw_{&raw} {}

[[nodiscard]] auto instance::get() noexcept -> raw::instance& {
    return *raw_;
}

[[nodiscard]] instance::operator raw::instance&() noexcept {
    return get();
}

surface_khr::deleter::deleter(raw::instance& instance) noexcept : instance_{std::ref(instance)} {}

void surface_khr::deleter::operator()(raw::surface_khr* ptr) noexcept {
    vkDestroySurfaceKHR(&instance_.get(), ptr, nullptr);
}

surface_khr::surface_khr(raw::surface_khr& raw, raw::instance& instance) noexcept
    : raw_{&raw, deleter{instance}} {}

[[nodiscard]] auto surface_khr::get() noexcept -> raw::surface_khr& {
    return *raw_;
}

[[nodiscard]] surface_khr::operator raw::surface_khr&() noexcept {
    return get();
}

device::device(raw::device& raw) noexcept : raw_{&raw} {}

[[nodiscard]] auto device::get() noexcept -> raw::device& {
    return *raw_;
}

[[nodiscard]] device::operator raw::device&() noexcept {
    return get();
}
}  // namespace hgn::raii