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

#include <cassert>
#include <cstdint>
#include <expected>
#include <ranges>
#include <vector>

#include <hgn/third_parties/vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include "hgn/allocator.hpp"
#include "hgn/device.hpp"
#include "hgn/enums.hpp"
#include "hgn/physical.hpp"
#include "hgn/raii/hardware.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class instance final {
  public:
    explicit instance(raw::instance& raw) noexcept : raw_{raw} {}

    // 物理デバイスの列挙
    [[nodiscard]] auto get_physicals() noexcept
        -> std::expected<std::vector<physical_device>, result> {
        auto count = std::uint32_t{};
        if (const auto res = vkEnumeratePhysicalDevices(&get(), &count, nullptr); res != VK_SUCCESS)
            return to_unexpected(res);

        auto devices = std::vector<raw::physical_device*>(count);
        if (const auto res = vkEnumeratePhysicalDevices(&get(), &count, devices.data());
            res != VK_SUCCESS)
            return to_unexpected(res);

        return devices |
               std::views::transform([](raw::physical_device* ptr) noexcept -> physical_device {
                   return physical_device{*ptr};
               }) |
               std::ranges::to<std::vector>();
    }

    [[nodiscard]] auto create_allocator(device& dev) noexcept -> std::expected<allocator, result> {
        auto info = VmaAllocatorCreateInfo{};

        info.vulkanApiVersion = VK_API_VERSION_1_3;
        info.instance         = &get();
        info.physicalDevice   = &dev.init_physical();
        info.device           = &dev.get();

        auto* raw = static_cast<raw::allocator*>(nullptr);
        return to_expected(vmaCreateAllocator(&info, &raw)).transform([&]() noexcept -> allocator {
            return allocator{*raw};
        });
    }

    [[nodiscard]] auto get() noexcept -> raw::instance& { return raw_.get(); }

  private:
    raii::instance raw_;
};
}  // namespace hgn