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

#include "hgn/queue.hpp"

#include <cstdint>
#include <expected>
#include <functional>
#include <vector>

#include <vulkan/vulkan.h>

#include "hgn/builder/queue.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/surface.hpp"

namespace hgn {
queue_family::queue_family(std::uint32_t index, raw::physical_device& physical)
    : index_{index},
      properties_{[&]() -> VkQueueFamilyProperties {
          auto count = 0u;
          vkGetPhysicalDeviceQueueFamilyProperties(&physical, &count, nullptr);

          auto properties = std::vector<VkQueueFamilyProperties>(count);
          vkGetPhysicalDeviceQueueFamilyProperties(&physical, &count, properties.data());
          return properties[index];
      }()},
      physical_{std::ref(physical)} {}

[[nodiscard]] auto queue_family::index() const noexcept -> std::uint32_t {
    return index_;
}

[[nodiscard]] auto queue_family::flags() const noexcept -> queue_flag_bits {
    const auto out = properties_.queueFlags;
    return static_cast<queue_flag_bits>(out);
}

[[nodiscard]] auto queue_family::is_supporting_surface(surface_khr& surface
) noexcept -> std::expected<bool, result> {
    auto supporting = VkBool32{};
    return to_expected(vkGetPhysicalDeviceSurfaceSupportKHR(
                           &physical_.get(), index(), &surface.get(), &supporting
                       ))
        .transform([&]() noexcept -> bool { return supporting != VK_FALSE; });
}

[[nodiscard]] auto queue_family::operator==(const queue_family& other) const noexcept -> bool {
    return index() == other.index();
}

queue::queue(raw::queue& raw) noexcept : raw_{std::ref(raw)} {}

[[nodiscard]] auto queue::get_present_executor() noexcept -> present_executor {
    return present_executor{get()};
}

[[nodiscard]] auto queue::get_submitter() noexcept -> submitter {
    return submitter{get()};
}

[[nodiscard]] auto queue::wait_idle() noexcept -> std::expected<void, result> {
    return to_expected(vkQueueWaitIdle(&get()));
}

[[nodiscard]] auto queue::get() noexcept -> raw::queue& {
    return raw_;
}
}  // namespace hgn