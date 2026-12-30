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

#pragma once

#include <array>
#include <cstdint>
#include <expected>
#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/rendering.hpp"

namespace hgn {
class graphics_pipeline_creator;
class vertex_attribute_pusher final {
  public:
    vertex_attribute_pusher(
        graphics_pipeline_creator&                      creator,
        const std::uint32_t                             location,
        std::vector<VkVertexInputAttributeDescription>& vec
    ) noexcept;

    auto format(const format fmt) noexcept -> vertex_attribute_pusher&;

    auto offset(const std::uint32_t n) noexcept -> vertex_attribute_pusher&;

    auto push() -> graphics_pipeline_creator&;

  private:
    VkVertexInputAttributeDescription                                      attribute_{};
    std::reference_wrapper<graphics_pipeline_creator>                      creator_;
    std::reference_wrapper<std::vector<VkVertexInputAttributeDescription>> vec_;
};

class graphics_pipeline_creator final {
  public:
    explicit graphics_pipeline_creator(raw::device& dev) noexcept;

    auto size(const std::uint32_t stride) noexcept -> graphics_pipeline_creator&;

    auto push_attribute(const std::uint32_t location) noexcept -> vertex_attribute_pusher;

    auto color_format(const format fmt) noexcept -> graphics_pipeline_creator&;

    auto push_shader(shader_module& shader, const shader_stage_flag_bits stage)
        -> graphics_pipeline_creator&;

    auto layout(pipeline_layout& layout) noexcept -> graphics_pipeline_creator&;

    auto depth_format(const format fmt) noexcept -> graphics_pipeline_creator&;

    [[nodiscard]] auto create() noexcept -> std::expected<graphics_pipeline, result>;

  private:
    VkGraphicsPipelineCreateInfo                   info_{};
    VkPipelineVertexInputStateCreateInfo           vertex_state_{};
    VkVertexInputBindingDescription                vertex_binding_{};
    std::vector<VkVertexInputAttributeDescription> vertex_attributes_;
    VkPipelineInputAssemblyStateCreateInfo         assembly_{};
    VkPipelineDynamicStateCreateInfo               dynamic_state_{};
    std::array<VkDynamicState, 2>                  dynamic_states_{};
    VkPipelineViewportStateCreateInfo              viewport_{};
    VkPipelineRasterizationStateCreateInfo         rasterization_{};
    VkPipelineMultisampleStateCreateInfo           multisample_{};  // NOLINT
    VkPipelineColorBlendAttachmentState            color_blend_attachment_{};
    VkPipelineColorBlendStateCreateInfo            color_blend_{};
    std::vector<VkPipelineShaderStageCreateInfo>   shaders_;
    VkPipelineRenderingCreateInfo                  rendering_{};
    VkFormat                                       color_attachment_{};
    std::reference_wrapper<raw::device>            dev_;
};
}  // namespace hgn