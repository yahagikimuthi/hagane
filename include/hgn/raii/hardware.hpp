// This file is part of hagane.

// Copyright © 2026 yahagikimuthi

// hagane is free software: you can redistribute it and/or modify it under the terms of the GNU
// General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// hagane is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
// the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details.

// You should have received a copy of the GNU General Public License along with hagane; see the
// file COPYING. If not, see <https://www.gnu.org/licenses/>.

#pragma once

#include <functional>
#include <memory>

#include <vulkan/vulkan.h>

#include "hgn/raw/raw.hpp"

namespace hgn::raii {
class instance final {
  public:
    explicit instance(raw::instance& raw) noexcept : raw_{&raw} {}

    instance(const instance&) noexcept                    = delete;
    auto operator=(const instance&) noexcept -> instance& = delete;
    instance(instance&&) noexcept                         = default;
    auto operator=(instance&&) & noexcept -> instance&    = default;
    auto operator=(instance&&) && noexcept -> instance&   = delete;
    ~instance() noexcept                                  = default;

    [[nodiscard]] auto get() noexcept -> raw::instance& { return *raw_; }

    [[nodiscard]] operator raw::instance&() noexcept { return get(); }

  private:
    std::unique_ptr<raw::instance, decltype([](raw::instance* ptr) noexcept -> void {
                        vkDestroyInstance(ptr, nullptr);
                    })>
        raw_;
};

class surface_khr final {
    class deleter final {
      public:
        explicit deleter(raw::instance& instance) noexcept : instance_{std::ref(instance)} {}

        void operator()(raw::surface_khr* ptr) noexcept {
            vkDestroySurfaceKHR(&instance_.get(), ptr, nullptr);
        }

      private:
        std::reference_wrapper<raw::instance> instance_;
    };

  public:
    surface_khr(raw::surface_khr& raw, raw::instance& instance) noexcept
        : raw_{&raw, deleter{instance}} {}

    surface_khr(const surface_khr&) noexcept                    = delete;
    auto operator=(const surface_khr&) noexcept -> surface_khr& = delete;
    surface_khr(surface_khr&&) noexcept                         = default;
    auto operator=(surface_khr&&) & noexcept -> surface_khr&    = default;
    auto operator=(surface_khr&&) && noexcept -> surface_khr&   = delete;
    ~surface_khr() noexcept                                     = default;

    [[nodiscard]] auto get() noexcept -> raw::surface_khr& { return *raw_; }

    [[nodiscard]] operator raw::surface_khr&() noexcept { return get(); }

  private:
    std::unique_ptr<raw::surface_khr, deleter> raw_;
};

class device final {
  public:
    explicit device(raw::device& raw) noexcept : raw_{&raw} {}

    device(const device&) noexcept                    = delete;
    auto operator=(const device&) noexcept -> device& = delete;
    device(device&&) noexcept                         = default;
    auto operator=(device&&) & noexcept -> device&    = default;
    auto operator=(device&&) && noexcept -> device&   = delete;
    ~device() noexcept                                = default;

    [[nodiscard]] auto get() noexcept -> raw::device& { return *raw_; }

    [[nodiscard]] operator raw::device&() noexcept { return get(); }

  private:
    std::unique_ptr<raw::device, decltype([](raw::device* ptr) noexcept -> void {
                        vkDestroyDevice(ptr, nullptr);
                    })>
        raw_;
};
}  // namespace hgn::raii