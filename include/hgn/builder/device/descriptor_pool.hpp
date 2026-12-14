#pragma once

#include <cstdint>
#include <expected>
#include <functional>
#include <vector>

#include <vulkan/vulkan.h>

#include "hgn/descriptor_pool.hpp"
#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"

namespace hgn {
class descriptor_pool_creator final {
  public:
    explicit descriptor_pool_creator(raw::device& dev) noexcept : dev_{std::ref(dev)} {
        info_.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    }

    [[nodiscard]] auto push_type(const descriptor_type type, const std::uint32_t count) noexcept
        -> descriptor_pool_creator& {
        sizes_.emplace_back(static_cast<VkDescriptorType>(type), count);
        return *this;
    }

    [[nodiscard]] auto max_sets(const std::uint32_t n) noexcept -> descriptor_pool_creator& {
        info_.maxSets = n;
        return *this;
    }

    [[nodiscard]] auto create() noexcept -> std::expected<descriptor_pool, result> {
        info_.poolSizeCount = static_cast<std::uint32_t>(sizes_.size());
        info_.pPoolSizes    = sizes_.data();

        auto* raw = static_cast<raw::descriptor_pool*>(nullptr);
        return to_expected(vkCreateDescriptorPool(&dev_.get(), &info_, nullptr, &raw))
            .transform([&]() noexcept -> descriptor_pool { return {*raw, dev_}; });
    }

  private:
    VkDescriptorPoolCreateInfo          info_{};
    std::vector<VkDescriptorPoolSize>   sizes_;
    std::reference_wrapper<raw::device> dev_;
};
}  // namespace hgn