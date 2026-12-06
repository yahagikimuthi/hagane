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