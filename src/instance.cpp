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

#include "hgn/instance.hpp"

#include <cstdint>
#include <expected>
#include <ranges>
#include <vector>

#include <vulkan/vulkan.h>

#include "hgn/allocator.hpp"
#include "hgn/device.hpp"
#include "hgn/enums.hpp"
#include "hgn/physical.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
instance::instance(raw::instance& raw) noexcept : raw_{raw} {}

[[nodiscard]] auto instance::get_physicals()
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

[[nodiscard]] auto instance::create_allocator(device& dev) -> std::expected<allocator, result> {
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

[[nodiscard]] auto instance::get() noexcept -> raw::instance& {
    return raw_.get();
}
}  // namespace hgn