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

#include "hgn/raii/sync.hpp"

#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/raw/raw.hpp"

namespace hgn::raii {
semaphore::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void semaphore::deleter::operator()(raw::semaphore* ptr) noexcept {
    vkDestroySemaphore(&dev_.get(), ptr, nullptr);
}

semaphore::semaphore(raw::semaphore& raw, raw::device& dev) noexcept : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto semaphore::get() noexcept -> raw::semaphore& {
    return *raw_;
}

[[nodiscard]] semaphore::operator raw::semaphore&() noexcept {
    return get();
}

fence::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void fence::deleter::operator()(raw::fence* ptr) noexcept {
    vkDestroyFence(&dev_.get(), ptr, nullptr);
}

[[nodiscard]] auto fence::deleter::device() noexcept -> raw::device& {
    return dev_;
}

fence::fence(raw::fence& raw, raw::device& dev) noexcept : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto fence::get() noexcept -> raw::fence& {
    return *raw_;
}

[[nodiscard]] fence::operator raw::fence&() noexcept {
    return get();
}

[[nodiscard]] auto fence::init_device() noexcept -> raw::device& {
    return raw_.get_deleter().device();
}
}  // namespace hgn::raii