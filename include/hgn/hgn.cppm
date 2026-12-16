module;

#include "hgn/allocator.hpp"
#include "hgn/buffer.hpp"
#include "hgn/command.hpp"
#include "hgn/compute.hpp"
#include "hgn/descriptor.hpp"
#include "hgn/descriptor_pool.hpp"
#include "hgn/device.hpp"
#include "hgn/enums.hpp"
#include "hgn/hgn.hpp"
#include "hgn/image.hpp"
#include "hgn/instance.hpp"
#include "hgn/physical.hpp"
#include "hgn/queue.hpp"
#include "hgn/rendering.hpp"
#include "hgn/surface.hpp"
#include "hgn/swapchain.hpp"
#include "hgn/sync.hpp"

export module hgn;

export namespace hgn {
using hgn::allocator;

using hgn::buffer;

using hgn::command_buffer;

using hgn::command_pool;

using hgn::compute_pipeline;

using hgn::descriptor_pool;

using hgn::descriptor_set_layout;

using hgn::descriptor_set;

using hgn::device;

using hgn::result;

using hgn::to_expected;
using hgn::to_unexpected;

using hgn::queue_flag_bits;

using hgn::operator|;
using hgn::operator&;

using hgn::format;

using hgn::color_space_khr;

using hgn::present_mode_khr;

using hgn::image_layout;

using hgn::image_aspect_flag_bits;

using hgn::operator|=;

using hgn::image_usage_flag_bits;

using hgn::buffer_usage_flag_bits;

using hgn::allocation_create_flag_bits;

using hgn::memory_usage;

using hgn::shader_stage_flag_bits;

using hgn::descriptor_type;

using hgn::pipeline_stage_flag_bits;

using hgn::pipeline_bind_point;

using hgn::extent2d;

using hgn::instance_creator;

using hgn::allocator_creator;

using hgn::image;

using hgn::borrowed_image;

using hgn::image_view;

using hgn::sampler;

using hgn::instance;

using hgn::physical_device;

using hgn::queue_family;

using hgn::queue;

using hgn::pipeline_layout;

using hgn::graphics_pipeline;

using hgn::surface_khr;

using hgn::swapchain_khr;

using hgn::semaphore;

using hgn::fence;
}  // namespace hgn