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

#include <cstdint>
#include <expected>
#include <functional>
#include <ranges>
#include <string>
#include <vector>

#include <vulkan/vulkan.h>

#include "hgn/device.hpp"
#include "hgn/enums.hpp"
#include "hgn/queue.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/surface.hpp"

namespace hgn {
class physical_device final {
  public:
    explicit physical_device(raw::physical_device& raw) noexcept : raw_{std::ref(raw)} {}

    [[nodiscard]] auto name() const noexcept -> std::string {
        const auto property = get_property();
        return std::string{static_cast<const char*>(property.deviceName)};
    }

    [[nodiscard]] auto is_supporting_depth_format(const format fmt) noexcept -> bool {
        auto properties = VkFormatProperties{};
        vkGetPhysicalDeviceFormatProperties(&get(), static_cast<VkFormat>(fmt), &properties);
        constexpr auto features = VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT;
        return (properties.optimalTilingFeatures & features) == features;
    }

    [[nodiscard]] auto get_queue_families() noexcept -> std::vector<queue_family> {
        auto count = std::uint32_t{};
        vkGetPhysicalDeviceQueueFamilyProperties(&get(), &count, nullptr);

        return std::views::indices(count) |
               std::views::transform([this](std::uint32_t index) noexcept -> queue_family {
                   return queue_family{index, get()};
               }) |
               std::ranges::to<std::vector>();
    }

    [[nodiscard]] auto create_device(
        const queue_family& family, bool use_rendering = false
    ) noexcept -> std::expected<device, result> {
        auto           device_queue   = VkDeviceQueueCreateInfo{};
        constexpr auto priority       = 1.f;
        device_queue.sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        device_queue.queueFamilyIndex = family.index();

        device_queue.queueCount = 1;  // キューファミリーから生成するキューの数
        // 優先順位(2つ作る場合はstd::array{1.f, 0.5f}.data()などを期待)
        device_queue.pQueuePriorities = &priority;

        auto info = VkDeviceCreateInfo{};
        auto features =
            VkPhysicalDeviceFeatures{};  // 物理デバイス機能(ゼロ初期化では何も指定しない)
        auto dynamic_rendering = VkPhysicalDeviceDynamicRenderingFeatures{};

        info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        if (use_rendering) {
            dynamic_rendering.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES;
            dynamic_rendering.dynamicRendering = VK_TRUE;
            info.pNext                         = &dynamic_rendering;
        }
        info.queueCreateInfoCount = 1;  // キューファミリーの数
        info.pQueueCreateInfos    = &device_queue;
        info.pEnabledFeatures     = &features;

        // 拡張機能名
        constexpr auto* extension = "VK_KHR_swapchain";
        if (use_rendering) {
            info.enabledExtensionCount   = 1;
            info.ppEnabledExtensionNames = &extension;
        }

        auto* raw = static_cast<raw::device*>(nullptr);
        return to_expected(vkCreateDevice(&get(), &info, nullptr, &raw))
            .transform([&]() noexcept -> device { return device{*raw, get()}; });
    }

    [[nodiscard]] auto current_extent(surface_khr& surface
    ) noexcept -> std::expected<extent2d, result> {
        auto capabilities = VkSurfaceCapabilitiesKHR{};  // NOLINT
        return to_expected(
                   vkGetPhysicalDeviceSurfaceCapabilitiesKHR(&get(), &surface.get(), &capabilities)
        )
            .transform([&]() noexcept -> extent2d { return capabilities.currentExtent; });
    }

    [[nodiscard]] auto get() noexcept -> raw::physical_device& { return raw_; }

    [[nodiscard]] auto get() const noexcept -> raw::physical_device& { return raw_; }

  private:
    [[nodiscard]] auto get_property() const noexcept -> VkPhysicalDeviceProperties {
        auto property = VkPhysicalDeviceProperties{};
        vkGetPhysicalDeviceProperties(&get(), &property);
        return property;
    }

    std::reference_wrapper<raw::physical_device> raw_;
};
}  // namespace hgn