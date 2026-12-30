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

#include "hgn/raii/image.hpp"

#include <functional>

#include <hgn/third_parties/vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include "hgn/raw/raw.hpp"

namespace hgn::raii {
swapchain_khr::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void swapchain_khr::deleter::operator()(raw::swapchain_khr* ptr) noexcept {
    vkDestroySwapchainKHR(&dev_.get(), ptr, nullptr);
}

[[nodiscard]] auto swapchain_khr::deleter::device() noexcept -> raw::device& {
    return dev_;
}

swapchain_khr::swapchain_khr(raw::swapchain_khr& raw, raw::device& dev) noexcept
    : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto swapchain_khr::get() noexcept -> raw::swapchain_khr& {
    return *raw_;
}

[[nodiscard]] swapchain_khr::operator raw::swapchain_khr&() noexcept {
    return get();
}

[[nodiscard]] auto swapchain_khr::init_device() noexcept -> raw::device& {
    return raw_.get_deleter().device();
}

image::deleter::deleter(raw::allocator& allocator, raw::allocation& allocation) noexcept
    : allocator_{std::ref(allocator)}, allocation_{std::ref(allocation)} {}

void image::deleter::operator()(raw::image* ptr) noexcept {
    vmaDestroyImage(&allocator_.get(), ptr, &allocation_.get());
}

image::image(raw::image& raw, raw::allocator& allocator, raw::allocation& alloc) noexcept
    : raw_{&raw, {allocator, alloc}} {}

[[nodiscard]] auto image::get() noexcept -> raw::image& {
    return *raw_;
}

[[nodiscard]] image::operator raw::image&() noexcept {
    return get();
}

image_view::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void image_view::deleter::operator()(raw::image_view* ptr) noexcept {
    vkDestroyImageView(&dev_.get(), ptr, nullptr);
}

image_view::image_view(raw::image_view& raw, raw::device& dev) noexcept
    : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto image_view::get() noexcept -> raw::image_view& {
    return *raw_;
}

[[nodiscard]] image_view::operator raw::image_view&() noexcept {
    return get();
}

sampler::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void sampler::deleter::operator()(raw::sampler* ptr) noexcept {
    vkDestroySampler(&dev_.get(), ptr, nullptr);
}

sampler::sampler(raw::sampler& raw, raw::device& dev) noexcept : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto sampler::get() noexcept -> raw::sampler& {
    return *raw_;
}

[[nodiscard]] sampler::operator raw::sampler&() noexcept {
    return get();
}
}  // namespace hgn::raii