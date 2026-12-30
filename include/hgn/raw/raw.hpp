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

#include <hgn/third_parties/vk_mem_alloc.h>
#include <vulkan/vulkan.h>

/**
 * @file Define type alias of incomplete vulkan and vulkan memory allocator handler
 *
 */

namespace hgn::raw {
using instance        = VkInstance_T;
using surface_khr     = VkSurfaceKHR_T;
using physical_device = VkPhysicalDevice_T;
using device          = VkDevice_T;
using queue           = VkQueue_T;
using semaphore       = VkSemaphore_T;
using fence           = VkFence_T;

using swapchain_khr = VkSwapchainKHR_T;
using image         = VkImage_T;
using image_view    = VkImageView_T;
using sampler       = VkSampler_T;

using command_pool   = VkCommandPool_T;
using command_buffer = VkCommandBuffer_T;

using buffer                = VkBuffer_T;
using shader_module         = VkShaderModule_T;
using pipeline_layout       = VkPipelineLayout_T;
using pipeline              = VkPipeline_T;
using descriptor_set_layout = VkDescriptorSetLayout_T;
using descriptor_pool       = VkDescriptorPool_T;
using descriptor_set        = VkDescriptorSet_T;

using allocator  = VmaAllocator_T;
using allocation = VmaAllocation_T;
}  // namespace hgn::raw