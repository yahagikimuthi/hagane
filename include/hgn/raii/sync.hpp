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

#include <functional>
#include <memory>

#include <vulkan/vulkan.h>

#include "hgn/raw/raw.hpp"

namespace hgn::raii {
class semaphore final {
    class deleter final {
      public:
        explicit deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

        void operator()(raw::semaphore* ptr) noexcept {
            vkDestroySemaphore(&dev_.get(), ptr, nullptr);
        }

      private:
        std::reference_wrapper<raw::device> dev_;
    };

  public:
    semaphore(raw::semaphore& raw, raw::device& dev) noexcept : raw_{&raw, deleter{dev}} {}

    semaphore(const semaphore&) noexcept                    = delete;
    auto operator=(const semaphore&) noexcept -> semaphore& = delete;
    semaphore(semaphore&&) noexcept                         = default;
    auto operator=(semaphore&&) & noexcept -> semaphore&    = default;
    auto operator=(semaphore&&) && noexcept -> semaphore&   = delete;
    ~semaphore() noexcept                                   = default;

    [[nodiscard]] auto get() noexcept -> raw::semaphore& { return *raw_; }

    [[nodiscard]] operator raw::semaphore&() noexcept { return get(); }

  private:
    std::unique_ptr<raw::semaphore, deleter> raw_;
};

class fence final {
    class deleter final {
      public:
        explicit deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

        void operator()(raw::fence* ptr) noexcept { vkDestroyFence(&dev_.get(), ptr, nullptr); }

        [[nodiscard]] auto device() noexcept -> raw::device& { return dev_; }

      private:
        std::reference_wrapper<raw::device> dev_;
    };

  public:
    fence(raw::fence& raw, raw::device& dev) noexcept : raw_{&raw, deleter{dev}} {}

    fence(const fence&) noexcept                    = delete;
    auto operator=(const fence&) noexcept -> fence& = delete;
    fence(fence&&) noexcept                         = default;
    auto operator=(fence&&) & noexcept -> fence&    = default;
    auto operator=(fence&&) && noexcept -> fence&   = delete;
    ~fence() noexcept                               = default;

    [[nodiscard]] auto get() noexcept -> raw::fence& { return *raw_; }

    [[nodiscard]] operator raw::fence&() noexcept { return get(); }

    [[nodiscard]] auto init_device() noexcept -> raw::device& {
        return raw_.get_deleter().device();
    }

  private:
    std::unique_ptr<raw::fence, deleter> raw_;
};
}  // namespace hgn::raii