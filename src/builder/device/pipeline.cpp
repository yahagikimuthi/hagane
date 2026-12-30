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

#include "hgn/builder/device/pipeline.hpp"

#include <cstdint>
#include <expected>
#include <functional>
#include <vector>

#include <vulkan/vulkan.h>

#include "hgn/enums.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/rendering.hpp"

namespace hgn {
vertex_attribute_pusher::vertex_attribute_pusher(
    graphics_pipeline_creator&                      creator,
    const std::uint32_t                             location,
    std::vector<VkVertexInputAttributeDescription>& vec
) noexcept
    : creator_{std::ref(creator)}, vec_{std::ref(vec)} {
    attribute_.binding  = 0;
    attribute_.location = location;
}

auto vertex_attribute_pusher::format(const enum format fmt) noexcept -> vertex_attribute_pusher& {
    attribute_.format = static_cast<VkFormat>(fmt);
    return *this;
}

auto vertex_attribute_pusher::offset(const std::uint32_t n) noexcept -> vertex_attribute_pusher& {
    attribute_.offset = n;
    return *this;
}

auto vertex_attribute_pusher::push() -> graphics_pipeline_creator& {
    auto& vec = vec_.get();
    vec.emplace_back(attribute_);
    return creator_;
}

graphics_pipeline_creator::graphics_pipeline_creator(raw::device& dev) noexcept
    : dev_{std::ref(dev)} {
    info_.sType      = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    info_.renderPass = nullptr;
    info_.subpass    = 0;

    vertex_state_.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

    vertex_binding_.binding   = 0;
    vertex_binding_.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

    assembly_.sType                  = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    assembly_.topology               = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    assembly_.primitiveRestartEnable = VK_FALSE;

    dynamic_states_      = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    dynamic_state_.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;

    viewport_.sType         = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewport_.viewportCount = 1;
    viewport_.scissorCount  = 1;

    rasterization_.sType            = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterization_.depthClampEnable = VK_FALSE;
    rasterization_.rasterizerDiscardEnable = VK_FALSE;
    rasterization_.polygonMode             = VK_POLYGON_MODE_FILL;
    rasterization_.lineWidth               = 1.f;
    rasterization_.cullMode                = VK_CULL_MODE_NONE;
    rasterization_.frontFace               = VK_FRONT_FACE_CLOCKWISE;
    rasterization_.depthBiasEnable         = VK_FALSE;

    multisample_.sType                = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisample_.sampleShadingEnable  = VK_FALSE;
    multisample_.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    color_blend_attachment_.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                                             VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    color_blend_attachment_.blendEnable = VK_FALSE;

    color_blend_.sType         = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    color_blend_.logicOpEnable = VK_FALSE;

    rendering_.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
}

auto graphics_pipeline_creator::size(const std::uint32_t stride
) noexcept -> graphics_pipeline_creator& {
    vertex_binding_.stride = stride;
    return *this;
}

auto graphics_pipeline_creator::push_attribute(const std::uint32_t location
) noexcept -> vertex_attribute_pusher {
    return {*this, location, vertex_attributes_};
}

auto graphics_pipeline_creator::color_format(const format fmt
) noexcept -> graphics_pipeline_creator& {
    color_attachment_ = static_cast<VkFormat>(fmt);
    return *this;
}

auto graphics_pipeline_creator::push_shader(
    shader_module& shader, const shader_stage_flag_bits stage
) -> graphics_pipeline_creator& {
    auto info   = VkPipelineShaderStageCreateInfo{};  // NOLINT
    info.sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    info.pName  = "main";
    info.module = &shader.get();
    info.stage  = static_cast<VkShaderStageFlagBits>(stage);
    shaders_.emplace_back(info);
    return *this;
}

auto graphics_pipeline_creator::layout(pipeline_layout& layout
) noexcept -> graphics_pipeline_creator& {
    info_.layout = &layout.get();
    return *this;
}

auto graphics_pipeline_creator::depth_format(const format fmt
) noexcept -> graphics_pipeline_creator& {
    rendering_.depthAttachmentFormat = static_cast<VkFormat>(fmt);
    return *this;
}

[[nodiscard]] auto graphics_pipeline_creator::create() noexcept
    -> std::expected<graphics_pipeline, result> {
    vertex_state_.vertexBindingDescriptionCount = 1;
    vertex_state_.pVertexBindingDescriptions    = &vertex_binding_;
    vertex_state_.vertexAttributeDescriptionCount =
        static_cast<std::uint32_t>(vertex_attributes_.size());
    vertex_state_.pVertexAttributeDescriptions = vertex_attributes_.data();

    dynamic_state_.dynamicStateCount = 2;
    dynamic_state_.pDynamicStates    = dynamic_states_.data();

    color_blend_.attachmentCount = 1;
    color_blend_.pAttachments    = &color_blend_attachment_;

    rendering_.colorAttachmentCount    = 1;
    rendering_.pColorAttachmentFormats = &color_attachment_;

    auto depth_stencil             = VkPipelineDepthStencilStateCreateInfo{};
    depth_stencil.sType            = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depth_stencil.depthTestEnable  = VK_TRUE;
    depth_stencil.depthWriteEnable = VK_TRUE;
    depth_stencil.depthCompareOp   = VK_COMPARE_OP_LESS;
    depth_stencil.depthBoundsTestEnable = VK_FALSE;
    depth_stencil.stencilTestEnable     = VK_FALSE;

    info_.pVertexInputState   = &vertex_state_;
    info_.pInputAssemblyState = &assembly_;
    info_.pDynamicState       = &dynamic_state_;
    info_.pViewportState      = &viewport_;
    info_.pRasterizationState = &rasterization_;
    info_.pMultisampleState   = &multisample_;
    info_.pColorBlendState    = &color_blend_;
    info_.stageCount          = static_cast<std::uint32_t>(shaders_.size());
    info_.pStages             = shaders_.data();
    info_.pNext               = &rendering_;
    info_.pDepthStencilState  = &depth_stencil;

    auto* raw = static_cast<raw::pipeline*>(nullptr);
    return to_expected(vkCreateGraphicsPipelines(&dev_.get(), nullptr, 1, &info_, nullptr, &raw))
        .transform([&]() noexcept -> graphics_pipeline {
            return graphics_pipeline{*raw, dev_.get()};
        });
}
}  // namespace hgn