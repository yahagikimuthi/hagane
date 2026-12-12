#pragma once

#include <cassert>
#include <cstdint>
#include <expected>
#include <functional>

#include <vulkan/vulkan.h>

#include "hgn/buffer.hpp"
#include "hgn/builder/command/begin_render.hpp"
#include "hgn/builder/command/image_barrier.hpp"
#include "hgn/compute.hpp"
#include "hgn/descriptor.hpp"
#include "hgn/enums.hpp"
#include "hgn/raii/command.hpp"
#include "hgn/raw/raw.hpp"
#include "hgn/rendering.hpp"

namespace hgn {
class command_buffer final {
  public:
    explicit command_buffer(raw::command_buffer& raw) noexcept : raw_{std::ref(raw)} {}

    [[nodiscard]] auto begin() noexcept -> std::expected<void, result> {
        auto info  = VkCommandBufferBeginInfo{};
        info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

        return to_expected(vkBeginCommandBuffer(&get(), &info));
    }

    [[nodiscard]] auto get_image_barrier_executor() noexcept -> image_barrier_executor {
        return image_barrier_executor{get()};
    }

    void barrier_buffer(
        buffer& buffer, const pipeline_stage_flag_bits src, const pipeline_stage_flag_bits dest
    ) noexcept {
        auto barrier                = VkBufferMemoryBarrier{};
        barrier.sType               = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
        barrier.srcAccessMask       = VK_ACCESS_SHADER_READ_BIT;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.buffer              = &buffer.get();
        barrier.offset              = 0;
        barrier.size                = VK_WHOLE_SIZE;

        vkCmdPipelineBarrier(
            &get(),
            static_cast<VkPipelineStageFlagBits>(src),
            static_cast<VkPipelineStageFlagBits>(dest),
            0,
            0,
            nullptr,
            1,
            &barrier,
            0,
            nullptr
        );
    }

    [[nodiscard]] auto get_begin_renderer() noexcept -> begin_renderer {
        return begin_renderer{get()};
    }

    void bind_pipeline(graphics_pipeline& pipe) noexcept {
        vkCmdBindPipeline(&get(), VK_PIPELINE_BIND_POINT_GRAPHICS, &pipe.get());
    }

    void bind_pipeline(compute_pipeline& pipe) noexcept {
        vkCmdBindPipeline(&get(), VK_PIPELINE_BIND_POINT_COMPUTE, &pipe.get());
    }

    void bind_vertex_buffer(buffer& buffer) noexcept {
        const auto offset = std::uint64_t{};
        auto*      ptr    = &buffer.get();
        vkCmdBindVertexBuffers(&get(), 0, 1, &ptr, &offset);
    }

    void bind_index_buffer(buffer& buffer) noexcept {
        vkCmdBindIndexBuffer(&get(), &buffer.get(), 0, VK_INDEX_TYPE_UINT32);
    }

    void bind_descriptor_set(
        pipeline_layout& layout, descriptor_set& set, const pipeline_bind_point point
    ) noexcept {
        auto* ptr = &set.get();
        vkCmdBindDescriptorSets(
            &get(), static_cast<VkPipelineBindPoint>(point), &layout.get(), 0, 1, &ptr, 0, nullptr
        );
    }

    void cpy_buffer_to_image(
        buffer& buffer, image& image, std::uint32_t width, std::uint32_t height
    ) noexcept {
        auto region                        = VkBufferImageCopy{};
        region.bufferOffset                = 0;
        region.bufferRowLength             = 0;
        region.bufferImageHeight           = 0;
        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.mipLevel   = 0;
        region.imageSubresource.layerCount = 1;
        region.imageOffset                 = {.x = 0, .y = 0, .z = 0};
        region.imageExtent                 = {.width = width, .height = height, .depth = 1};

        vkCmdCopyBufferToImage(
            &get(), &buffer.get(), &image.get(), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region
        );
    }

    void cpy_buffer(buffer& from, buffer& to) noexcept {
        auto region = VkBufferCopy{};
        region.size = from.size();

        vkCmdCopyBuffer(&get(), &from.get(), &to.get(), 1, &region);
    }

    // TODO コンセプトを考える
    //  クラスか算術型であることが望ましい
    template <typename T>
    void push_constants(
        pipeline_layout& layout, const shader_stage_flag_bits flag, const T& constant
    ) noexcept {
        vkCmdPushConstants(
            &get(),
            &layout.get(),
            static_cast<VkShaderStageFlagBits>(flag),
            0,
            sizeof(constant),
            &constant
        );
    }

    void draw(const std::uint32_t vertex_count, const std::uint32_t instance_count) noexcept {
        vkCmdDraw(&get(), vertex_count, instance_count, 0, 1);
    }

    void draw_indexed(
        const std::uint32_t index_count, const std::uint32_t instance_count
    ) noexcept {
        draw_indexed(index_count, instance_count, 0, 0);
    }

    void draw_indexed(
        const std::uint32_t index_count,
        const std::uint32_t instance_count,
        const std::uint32_t first_index,
        const std::uint32_t vertex_offset
    ) noexcept {
        vkCmdDrawIndexed(
            &get(),
            index_count,
            instance_count,
            first_index,
            static_cast<std::int32_t>(vertex_offset),
            0
        );
    }

    void set_extent(const extent2d extent) noexcept {
        auto vp     = VkViewport{};
        vp.y        = static_cast<float>(extent.height);
        vp.width    = static_cast<float>(extent.width);
        vp.height   = -static_cast<float>(extent.height);
        vp.minDepth = 0;
        vp.maxDepth = 1;

        vkCmdSetViewport(&get(), 0, 1, &vp);

        auto scissor   = VkRect2D{};
        scissor.offset = {.x = 0, .y = 0};
        scissor.extent = extent;

        vkCmdSetScissor(&get(), 0, 1, &scissor);
    }

    void set_viewport(const float width, const float height) noexcept {
        auto vp     = VkViewport{};
        vp.y        = height;
        vp.width    = width;
        vp.height   = -height;
        vp.minDepth = 0;
        vp.maxDepth = 1;

        vkCmdSetViewport(&get(), 0, 1, &vp);
    }

    void end_rendering() noexcept { vkCmdEndRendering(&get()); }

    [[nodiscard]] auto end() noexcept -> std::expected<void, result> {
        return to_expected(vkEndCommandBuffer(&get()));
    }

    void set_scissor(const std::uint32_t width, const std::uint32_t height) noexcept {
        auto scissor   = VkRect2D{};
        scissor.offset = {.x = 0, .y = 0};
        scissor.extent = {.width = width, .height = height};

        vkCmdSetScissor(&get(), 0, 1, &scissor);
    }

    void dispatch(const std::uint32_t x, const std::uint32_t y, const std::uint32_t z) noexcept {
        vkCmdDispatch(&get(), x, y, z);
    }

    [[nodiscard]] auto get() noexcept -> raw::command_buffer& { return raw_; }

  private:
    std::reference_wrapper<raw::command_buffer> raw_;
};

class command_pool final {
  public:
    command_pool(raw::command_pool& raw, raw::device& dev) noexcept : raw_{raw, dev} {}

    [[nodiscard]] auto get_buffer() noexcept -> std::expected<command_buffer, result> {
        auto info  = VkCommandBufferAllocateInfo{};
        info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;

        // コマンドバッファのレベルを示す
        // これは選択可能
        // PRIMARYは直接キューにSubmitできるメイン
        // SECONDARYはプライマリから呼び出して実行するためのサブ
        info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;

        // 一度に割り当てるコマンドバッファの数
        // 複数の場合も配列として渡すことが可能
        info.commandBufferCount = 1;
        info.commandPool        = &get();

        auto* raw = static_cast<raw::command_buffer*>(nullptr);
        return to_expected(vkAllocateCommandBuffers(&raw_.init_device(), &info, &raw))
            .transform([&]() noexcept -> command_buffer { return command_buffer{*raw}; });
    }

    [[nodiscard]] auto get() noexcept -> raw::command_pool& { return raw_; }

  private:
    raii::command_pool raw_;
};
}  // namespace hgn