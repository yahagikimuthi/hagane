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

#include "hgn/raii/rendering.hpp"

#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/raw/raw.hpp"

namespace hgn::raii {
pipeline_layout::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void pipeline_layout::deleter::operator()(raw::pipeline_layout* ptr) noexcept {
    vkDestroyPipelineLayout(&dev_.get(), ptr, nullptr);
}

pipeline_layout::pipeline_layout(raw::pipeline_layout& raw, raw::device& dev) noexcept
    : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto pipeline_layout::get() noexcept -> raw::pipeline_layout& {
    return *raw_;
}

[[nodiscard]] pipeline_layout::operator raw::pipeline_layout&() noexcept {
    return get();
}

pipeline::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void pipeline::deleter::operator()(raw::pipeline* ptr) noexcept {
    vkDestroyPipeline(&dev_.get(), ptr, nullptr);
}

pipeline::pipeline(raw::pipeline& raw, raw::device& dev) noexcept : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto pipeline::get() noexcept -> raw::pipeline& {
    return *raw_;
}

[[nodiscard]] pipeline::operator raw::pipeline&() noexcept {
    return get();
}

shader_module::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void shader_module::deleter::operator()(raw::shader_module* ptr) noexcept {
    vkDestroyShaderModule(&dev_.get(), ptr, nullptr);
}

shader_module::shader_module(raw::shader_module& raw, raw::device& dev) noexcept
    : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto shader_module::get() noexcept -> raw::shader_module& {
    return *raw_;
}

[[nodiscard]] shader_module::operator raw::shader_module&() noexcept {
    return get();
}

descriptor_set_layout::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void descriptor_set_layout::deleter::operator()(raw::descriptor_set_layout* ptr) noexcept {
    vkDestroyDescriptorSetLayout(&dev_.get(), ptr, nullptr);
}

descriptor_set_layout::descriptor_set_layout(
    raw::descriptor_set_layout& raw, raw::device& dev
) noexcept
    : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto descriptor_set_layout::get() noexcept -> raw::descriptor_set_layout& {
    return *raw_;
}

[[nodiscard]] descriptor_set_layout::operator raw::descriptor_set_layout&() noexcept {
    return get();
}

descriptor_pool::deleter::deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

void descriptor_pool::deleter::operator()(raw::descriptor_pool* ptr) noexcept {
    vkDestroyDescriptorPool(&dev_.get(), ptr, nullptr);
}

[[nodiscard]] auto descriptor_pool::deleter::device() noexcept -> raw::device& {
    return dev_;
}

descriptor_pool::descriptor_pool(raw::descriptor_pool& raw, raw::device& dev) noexcept
    : raw_{&raw, deleter{dev}} {}

[[nodiscard]] auto descriptor_pool::get() noexcept -> raw::descriptor_pool& {
    return *raw_;
}

[[nodiscard]] descriptor_pool::operator raw::descriptor_pool&() noexcept {
    return get();
}

[[nodiscard]] auto descriptor_pool::init_device() noexcept -> raw::device& {
    return raw_.get_deleter().device();
}
}  // namespace hgn::raii