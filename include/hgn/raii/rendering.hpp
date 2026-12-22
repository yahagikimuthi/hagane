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
class pipeline_layout final {
    class deleter final {
      public:
        explicit deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

        void operator()(raw::pipeline_layout* ptr) noexcept {
            vkDestroyPipelineLayout(&dev_.get(), ptr, nullptr);
        }

      private:
        std::reference_wrapper<raw::device> dev_;
    };

  public:
    pipeline_layout(raw::pipeline_layout& raw, raw::device& dev) noexcept
        : raw_{&raw, deleter{dev}} {}

    pipeline_layout(const pipeline_layout&) noexcept                    = delete;
    auto operator=(const pipeline_layout&) noexcept -> pipeline_layout& = delete;
    pipeline_layout(pipeline_layout&&) noexcept                         = default;
    auto operator=(pipeline_layout&&) & noexcept -> pipeline_layout&    = default;
    auto operator=(pipeline_layout&&) && noexcept -> pipeline_layout&   = delete;
    ~pipeline_layout() noexcept                                         = default;

    [[nodiscard]] auto get() noexcept -> raw::pipeline_layout& { return *raw_; }

    [[nodiscard]] operator raw::pipeline_layout&() noexcept { return get(); }

  private:
    std::unique_ptr<raw::pipeline_layout, deleter> raw_;
};

class pipeline final {
    class deleter final {
      public:
        explicit deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

        void operator()(raw::pipeline* ptr) noexcept {
            vkDestroyPipeline(&dev_.get(), ptr, nullptr);
        }

      private:
        std::reference_wrapper<raw::device> dev_;
    };

  public:
    pipeline(raw::pipeline& raw, raw::device& dev) noexcept : raw_{&raw, deleter{dev}} {}

    pipeline(const pipeline&) noexcept                    = delete;
    auto operator=(const pipeline&) noexcept -> pipeline& = delete;
    pipeline(pipeline&&) noexcept                         = default;
    auto operator=(pipeline&&) & noexcept -> pipeline&    = default;
    auto operator=(pipeline&&) && noexcept -> pipeline&   = delete;
    ~pipeline() noexcept                                  = default;

    [[nodiscard]] auto get() noexcept -> raw::pipeline& { return *raw_; }

    [[nodiscard]] operator raw::pipeline&() noexcept { return get(); }

  private:
    std::unique_ptr<raw::pipeline, deleter> raw_;
};

class shader_module final {
    class deleter final {
      public:
        explicit deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

        void operator()(raw::shader_module* ptr) noexcept {
            vkDestroyShaderModule(&dev_.get(), ptr, nullptr);
        }

      private:
        std::reference_wrapper<raw::device> dev_;
    };

  public:
    shader_module(raw::shader_module& raw, raw::device& dev) noexcept : raw_{&raw, deleter{dev}} {}

    shader_module(const shader_module&) noexcept                    = delete;
    auto operator=(const shader_module&) noexcept -> shader_module& = delete;
    shader_module(shader_module&&) noexcept                         = default;
    auto operator=(shader_module&&) & noexcept -> shader_module&    = default;
    auto operator=(shader_module&&) && noexcept -> shader_module&   = delete;
    ~shader_module() noexcept                                       = default;

    [[nodiscard]] auto get() noexcept -> raw::shader_module& { return *raw_; }

    [[nodiscard]] operator raw::shader_module&() noexcept { return get(); }

  private:
    std::unique_ptr<raw::shader_module, deleter> raw_;
};

class descriptor_set_layout final {
    class deleter final {
      public:
        explicit deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

        void operator()(raw::descriptor_set_layout* ptr) noexcept {
            vkDestroyDescriptorSetLayout(&dev_.get(), ptr, nullptr);
        }

      private:
        std::reference_wrapper<raw::device> dev_;
    };

  public:
    descriptor_set_layout(raw::descriptor_set_layout& raw, raw::device& dev) noexcept
        : raw_{&raw, deleter{dev}} {}

    descriptor_set_layout(const descriptor_set_layout&) noexcept                    = delete;
    auto operator=(const descriptor_set_layout&) noexcept -> descriptor_set_layout& = delete;
    descriptor_set_layout(descriptor_set_layout&&) noexcept                         = default;
    auto operator=(descriptor_set_layout&&) & noexcept -> descriptor_set_layout&    = default;
    auto operator=(descriptor_set_layout&&) && noexcept -> descriptor_set_layout&   = delete;
    ~descriptor_set_layout() noexcept                                               = default;

    [[nodiscard]] auto get() noexcept -> raw::descriptor_set_layout& { return *raw_; }

    [[nodiscard]] operator raw::descriptor_set_layout&() noexcept { return get(); }

  private:
    std::unique_ptr<raw::descriptor_set_layout, deleter> raw_;
};

class descriptor_pool final {
    class deleter final {
      public:
        explicit deleter(raw::device& dev) noexcept : dev_{std::ref(dev)} {}

        void operator()(raw::descriptor_pool* ptr) noexcept {
            vkDestroyDescriptorPool(&dev_.get(), ptr, nullptr);
        }

        [[nodiscard]] auto device() noexcept -> raw::device& { return dev_; }

      private:
        std::reference_wrapper<raw::device> dev_;
    };

  public:
    descriptor_pool(raw::descriptor_pool& raw, raw::device& dev) noexcept
        : raw_{&raw, deleter{dev}} {}

    descriptor_pool(const descriptor_pool&) noexcept                    = delete;
    auto operator=(const descriptor_pool&) noexcept -> descriptor_pool& = delete;
    descriptor_pool(descriptor_pool&&) noexcept                         = default;
    auto operator=(descriptor_pool&&) & noexcept -> descriptor_pool&    = default;
    auto operator=(descriptor_pool&&) && noexcept -> descriptor_pool&   = delete;
    ~descriptor_pool() noexcept                                         = default;

    [[nodiscard]] auto get() noexcept -> raw::descriptor_pool& { return *raw_; }

    [[nodiscard]] operator raw::descriptor_pool&() noexcept { return get(); }

    [[nodiscard]] auto init_device() noexcept -> raw::device& {
        return raw_.get_deleter().device();
    }

  private:
    std::unique_ptr<raw::descriptor_pool, deleter> raw_;
};
}  // namespace hgn::raii