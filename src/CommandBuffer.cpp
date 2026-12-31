#include <dvk/CommandBuffer.hpp>

#include <utility>
#include <stdexcept>

using namespace dvk;

// CommandBuffer
CommandBuffer::CommandBuffer(vk::raii::CommandBuffer commandBuffer)
    : commandBuffer(std::move(commandBuffer)) {
    bindPoint = vk::PipelineBindPoint::eGraphics;
}

const vk::raii::CommandBuffer& CommandBuffer::GetCommandBuffer() const {
    return commandBuffer;
}

CommandBuffer& CommandBuffer::InsertLabel(const std::string& label, glm::vec4 color) {
#if defined(DVK_ENABLE_DEBUG_LABELS)
    std::array colorArray = {color.r, color.g, color.b, color.a};
    if (!label.empty()) commandBuffer.insertDebugUtilsLabelEXT({
        .pLabelName = label.c_str(),
        .color = colorArray,
    });
#endif
    return *this;
}
CommandBuffer& CommandBuffer::BeginRegion(const std::string& label, glm::vec4 color) {
#if defined(DVK_ENABLE_DEBUG_LABELS)
    std::array colorArray = {color.r, color.g, color.b, color.a};
    if (!label.empty()) commandBuffer.beginDebugUtilsLabelEXT({
        .pLabelName = label.c_str(),
        .color = colorArray,
    });
#endif
    return *this;
}
CommandBuffer& CommandBuffer::EndRegion() {
#if defined(DVK_ENABLE_DEBUG_LABELS)
    commandBuffer.endDebugUtilsLabelEXT();
#endif
    return *this;
}

CommandBuffer::BarrierBuilder CommandBuffer::InsertBarriers() {
    return BarrierBuilder(*this);
}

CommandBuffer& CommandBuffer::FillBuffer(const Buffer::Ref& buffer, uint32_t data, vk::DeviceSize offset, vk::DeviceSize length) {
    commandBuffer.fillBuffer(buffer->GetBuffer(), offset, length, data);
    return *this;
}

CommandBuffer::BufferCopyBuilder CommandBuffer::CopyBuffer(const Buffer::Ref& from, const Buffer::Ref& to) {
    return BufferCopyBuilder(*this, from, to);
}

CommandBuffer::ImageBlitBuilder CommandBuffer::BlitImage() {
    return ImageBlitBuilder(*this);
}

CommandBuffer::ImageToBufferCopyBuilder CommandBuffer::CopyImageToBuffer() {
    return ImageToBufferCopyBuilder(*this);
}

CommandBuffer::RenderingBuilder CommandBuffer::BeginRendering() {
    return RenderingBuilder(*this);
}

CommandBuffer& CommandBuffer::EndRendering() {
    commandBuffer.endRendering();
    return *this;
}

CommandBuffer& CommandBuffer::SetViewport(glm::vec2 offset, glm::vec2 extent, float minDepth, float maxDepth) {
    commandBuffer.setViewport(0, { vk::Viewport {
        .x = offset.x,
        .y = offset.y,
        .width = extent.x,
        .height = extent.y,
        .minDepth = minDepth,
        .maxDepth = maxDepth,
    }});
    return *this;
}

CommandBuffer& CommandBuffer::SetViewport(const std::vector<vk::Viewport>& viewports) {
    commandBuffer.setViewport(0, viewports);
    return *this;
}

CommandBuffer& CommandBuffer::SetScissor(vk::Offset2D offset, vk::Extent2D extent) {
    commandBuffer.setScissor(0, { vk::Rect2D {
        .offset = offset,
        .extent = extent,
    }});
    return *this;
}

CommandBuffer& CommandBuffer::SetScissor(const std::vector<vk::Rect2D>& scissors) {
    commandBuffer.setScissor(0, scissors);
    return *this;
}

CommandBuffer& CommandBuffer::SetGraphicsPipeline(const dvk::GraphicsPipeline::Ref& pipeline) {
    bindPoint = vk::PipelineBindPoint::eGraphics;
    pipelineLayout = pipeline->GetLayout();
    commandBuffer.bindPipeline(bindPoint, pipeline->GetPipeline());
    return *this;
}

CommandBuffer& CommandBuffer::SetComputePipeline(const dvk::ComputePipeline::Ref& pipeline) {
    bindPoint = vk::PipelineBindPoint::eCompute;
    pipelineLayout = pipeline->GetLayout();
    commandBuffer.bindPipeline(bindPoint, pipeline->GetPipeline());
    return *this;
}

CommandBuffer& CommandBuffer::SetBindSet(uint32_t binding, const dvk::BindSet::Ref& bindSet) {
    commandBuffer.bindDescriptorSets(bindPoint, pipelineLayout->GetPipelineLayout(), binding, *bindSet->GetDescriptorSet(), nullptr);
    return *this;
}

CommandBuffer& CommandBuffer::SetVertexBuffer(uint32_t location, const Buffer::Ref& buffer, vk::DeviceSize offset) {
    commandBuffer.bindVertexBuffers(0, *buffer->GetBuffer(), { offset });
    return *this;
}

CommandBuffer& CommandBuffer::SetIndexBuffer(const Buffer::Ref& buffer, vk::IndexType indexType, vk::DeviceSize offset) {
    commandBuffer.bindIndexBuffer(buffer->GetBuffer(), offset, indexType);
    return *this;
}

CommandBuffer& CommandBuffer::Draw(uint32_t vertexCount, uint32_t vertexOffset) {
    commandBuffer.draw(vertexCount, 1, vertexOffset, 0);
    return *this;
}

CommandBuffer& CommandBuffer::DrawInstances(uint32_t vertexCount, uint32_t instanceCount, uint32_t vertexOffset, uint32_t instanceOffset) {
    commandBuffer.draw(vertexCount, instanceCount, vertexOffset, instanceOffset);
    return *this;
}

CommandBuffer& CommandBuffer::DrawIndexed(uint32_t indexCount, uint32_t indexOffset, int32_t vertexOffset) {
    commandBuffer.drawIndexed(indexCount, 1, indexOffset, vertexOffset, 0);
    return *this;
}

CommandBuffer& CommandBuffer::DrawInstancesIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t indexOffset, int32_t vertexOffset, uint32_t instanceOffset) {
    commandBuffer.drawIndexed(indexCount, instanceCount, indexOffset, vertexOffset, instanceOffset);
    return *this;
}

CommandBuffer& CommandBuffer::DrawIndirect(const Buffer::Ref& buffer, uint32_t drawCount, vk::DeviceSize offset, uint32_t stride) {
    commandBuffer.drawIndirect(buffer->GetBuffer(), offset, drawCount, stride);
    return *this;
}

CommandBuffer& CommandBuffer::DrawIndexedIndirect(const Buffer::Ref& buffer, uint32_t drawCount, vk::DeviceSize offset, uint32_t stride) {
    commandBuffer.drawIndexedIndirect(buffer->GetBuffer(), offset, drawCount, stride);
    return *this;
}

CommandBuffer& CommandBuffer::DrawIndirectCount(const Buffer::Ref& indirectBuffer, const Buffer::Ref& countBuffer, uint32_t maxDrawCount, vk::DeviceSize indirectBufferOffset, vk::DeviceSize countBufferOffset, uint32_t indirectBufferStride) {
    commandBuffer.drawIndirectCount(indirectBuffer->GetBuffer(), indirectBufferOffset, countBuffer->GetBuffer(), countBufferOffset, maxDrawCount, indirectBufferStride);
    return *this;
}

CommandBuffer& CommandBuffer::DrawIndexedIndirectCount(const Buffer::Ref& indirectBuffer, const Buffer::Ref& countBuffer, uint32_t maxDrawCount, vk::DeviceSize indirectBufferOffset, vk::DeviceSize countBufferOffset, uint32_t indirectBufferStride) {
    commandBuffer.drawIndexedIndirectCount(indirectBuffer->GetBuffer(), indirectBufferOffset, countBuffer->GetBuffer(), countBufferOffset, maxDrawCount, indirectBufferStride);
    return *this;
}

CommandBuffer& CommandBuffer::Dispatch(uint32_t xCount, uint32_t yCount, uint32_t zCount) {
    commandBuffer.dispatch(xCount, yCount, zCount);
    return *this;
}

CommandBuffer& CommandBuffer::DispatchIndirect(const Buffer::Ref& buffer, vk::DeviceSize offset) {
    commandBuffer.dispatchIndirect(buffer->GetBuffer(), offset);
    return *this;
}

void CommandBuffer::insertBarrier(const vk::DependencyInfo& dependencyInfo) const {
    commandBuffer.pipelineBarrier2(dependencyInfo);
}

void CommandBuffer::copyBuffer(const vk::raii::Buffer& src, const vk::raii::Buffer& dst, const std::vector<vk::BufferCopy>& regions) {
    commandBuffer.copyBuffer(src, dst, regions);
}

void CommandBuffer::beginRendering(const vk::RenderingInfo& renderingInfo) {
    commandBuffer.beginRendering(renderingInfo);
}

void CommandBuffer::blitImage(
    vk::Image src,
    vk::ImageLayout srcLayout,
    vk::Image dst,
    vk::ImageLayout dstLayout,
    const std::vector<vk::ImageBlit>& regions,
    vk::Filter filter
) {
    commandBuffer.blitImage(
        src,
        srcLayout,
        dst,
        dstLayout,
        regions,
        filter);
}

void CommandBuffer::copyImageToBuffer(
    vk::Image src,
    vk::ImageLayout srcLayout,
    vk::Buffer dst,
    const std::vector<vk::BufferImageCopy>& regions
) {
    commandBuffer.copyImageToBuffer(
        src,
        srcLayout,
        dst,
        regions);
}

// Barrier Builder
CommandBuffer::BarrierBuilder::BarrierBuilder(CommandBuffer& commandBuffer) : commandBuffer(commandBuffer) { }

CommandBuffer::MemoryBarrierBuilder CommandBuffer::BarrierBuilder::AddMemoryBarrier() {
    return MemoryBarrierBuilder(*this);
}

CommandBuffer::BufferBarrierBuilder CommandBuffer::BarrierBuilder::AddBufferBarrier() {
    return BufferBarrierBuilder(*this);
}

CommandBuffer::ImageBarrierBuilder CommandBuffer::BarrierBuilder::AddImageBarrier() {
    return ImageBarrierBuilder(*this);
}

void CommandBuffer::BarrierBuilder::addMemoryBarrier(vk::MemoryBarrier2 memoryBarrier) {
    memoryBarriers.emplace_back(std::move(memoryBarrier));
}

void CommandBuffer::BarrierBuilder::addBufferBarrier(vk::BufferMemoryBarrier2 bufferBarrier) {
    bufferBarriers.emplace_back(std::move(bufferBarrier));
}

void CommandBuffer::BarrierBuilder::addImageBarrier(vk::ImageMemoryBarrier2 imageBarrier) {
    imageBarriers.emplace_back(std::move(imageBarrier));
}

CommandBuffer& CommandBuffer::BarrierBuilder::FinishBarriers() {
    commandBuffer.insertBarrier({
        .memoryBarrierCount = static_cast<uint32_t>(memoryBarriers.size()),
        .pMemoryBarriers = memoryBarriers.data(),
        .bufferMemoryBarrierCount = static_cast<uint32_t>(bufferBarriers.size()),
        .pBufferMemoryBarriers = bufferBarriers.data(),
        .imageMemoryBarrierCount = static_cast<uint32_t>(imageBarriers.size()),
        .pImageMemoryBarriers = imageBarriers.data(),
    });
    return commandBuffer;
}

// PipelineBarrier Builder
CommandBuffer::MemoryBarrierBuilder::MemoryBarrierBuilder(BarrierBuilder& builder) : builder(builder) { }

CommandBuffer::MemoryBarrierBuilder& CommandBuffer::MemoryBarrierBuilder::SetStages(vk::PipelineStageFlags2 src, vk::PipelineStageFlags2 dst) {
    memoryBarrier.srcStageMask = src;
    memoryBarrier.dstStageMask = dst;
    return *this;
}

CommandBuffer::MemoryBarrierBuilder& CommandBuffer::MemoryBarrierBuilder::SetAccess(vk::AccessFlags2 src, vk::AccessFlags2 dst) {
    memoryBarrier.srcAccessMask = src;
    memoryBarrier.dstAccessMask = dst;
    return *this;
}

CommandBuffer::BarrierBuilder& CommandBuffer::MemoryBarrierBuilder::FinishMemoryBarrier() {
    builder.addMemoryBarrier(std::move(memoryBarrier));
    return builder;
}

// BufferBarrier Builder
CommandBuffer::BufferBarrierBuilder::BufferBarrierBuilder(BarrierBuilder& builder) : builder(builder) {
    bufferBarrier.offset = 0;
    bufferBarrier.size = vk::WholeSize;
}

CommandBuffer::BufferBarrierBuilder& CommandBuffer::BufferBarrierBuilder::SetBuffer(const dvk::Buffer::Ref& buffer) {
    bufferBarrier.buffer = buffer->GetBuffer();
    return *this;
}
CommandBuffer::BufferBarrierBuilder& CommandBuffer::BufferBarrierBuilder::SetBuffer(const vk::raii::Buffer& buffer) {
    bufferBarrier.buffer = buffer;
    return *this;
}

CommandBuffer::BufferBarrierBuilder& CommandBuffer::BufferBarrierBuilder::SetRange(vk::DeviceSize offset, vk::DeviceSize size) {
    bufferBarrier.offset = offset;
    bufferBarrier.size = size;
    return *this;
}

CommandBuffer::BufferBarrierBuilder& CommandBuffer::BufferBarrierBuilder::SetQueues(uint32_t srcQueueFamily, uint32_t dstQueueFamily) {
    bufferBarrier.srcQueueFamilyIndex = srcQueueFamily;
    bufferBarrier.dstQueueFamilyIndex = dstQueueFamily;
    return *this;
}

CommandBuffer::BufferBarrierBuilder& CommandBuffer::BufferBarrierBuilder::SetStages(vk::PipelineStageFlags2 src, vk::PipelineStageFlags2 dst) {
    bufferBarrier.srcStageMask = src;
    bufferBarrier.dstStageMask = dst;
    return *this;
}

CommandBuffer::BufferBarrierBuilder& CommandBuffer::BufferBarrierBuilder::SetAccess(vk::AccessFlags2 src, vk::AccessFlags2 dst) {
    bufferBarrier.srcAccessMask = src;
    bufferBarrier.dstAccessMask = dst;
    return *this;
}

CommandBuffer::BarrierBuilder& CommandBuffer::BufferBarrierBuilder::FinishBufferBarrier() {
    builder.addBufferBarrier(std::move(bufferBarrier));
    return builder;
}

// ImageBarrier Builder
static bool shouldInferSrcStageFromDstLayout(vk::ImageLayout oldLayout, vk::ImageLayout newLayout) {
    return oldLayout == vk::ImageLayout::eUndefined
        && (newLayout == vk::ImageLayout::eColorAttachmentOptimal
         || newLayout == vk::ImageLayout::eDepthAttachmentOptimal
         || newLayout == vk::ImageLayout::eStencilAttachmentOptimal
        );
}
static vk::PipelineStageFlags2 inferStageFromLayout(vk::ImageLayout layout) {
    switch (layout) {
        case vk::ImageLayout::eUndefined: return vk::PipelineStageFlagBits2::eTopOfPipe;
        case vk::ImageLayout::eTransferSrcOptimal: return vk::PipelineStageFlagBits2::eTransfer;
        case vk::ImageLayout::eTransferDstOptimal: return vk::PipelineStageFlagBits2::eTransfer;
        case vk::ImageLayout::eColorAttachmentOptimal: return vk::PipelineStageFlagBits2::eColorAttachmentOutput;
        case vk::ImageLayout::eDepthAttachmentOptimal: return vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests;
        case vk::ImageLayout::eStencilAttachmentOptimal: return vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests;
        case vk::ImageLayout::eShaderReadOnlyOptimal: return vk::PipelineStageFlagBits2::ePreRasterizationShaders | vk::PipelineStageFlagBits2::eComputeShader | vk::PipelineStageFlagBits2::eFragmentShader;
        case vk::ImageLayout::eGeneral: return vk::PipelineStageFlagBits2::eComputeShader;
        default:
            throw std::invalid_argument("Cannot infer stage from layout!");
    }
}
static vk::AccessFlags2 inferAccessFromLayout(vk::ImageLayout layout) {
    switch (layout) {
        case vk::ImageLayout::eUndefined: return {};
        case vk::ImageLayout::eTransferSrcOptimal: return vk::AccessFlagBits2::eTransferRead;
        case vk::ImageLayout::eTransferDstOptimal: return vk::AccessFlagBits2::eTransferWrite;
        case vk::ImageLayout::eColorAttachmentOptimal: return vk::AccessFlagBits2::eColorAttachmentWrite;
        case vk::ImageLayout::eDepthAttachmentOptimal: return vk::AccessFlagBits2::eDepthStencilAttachmentWrite;
        case vk::ImageLayout::eStencilAttachmentOptimal: return vk::AccessFlagBits2::eDepthStencilAttachmentWrite;
        case vk::ImageLayout::eShaderReadOnlyOptimal: return vk::AccessFlagBits2::eShaderRead;
        case vk::ImageLayout::eGeneral: return vk::AccessFlagBits2::eShaderRead | vk::AccessFlagBits2::eShaderWrite;
        default:
            throw std::invalid_argument("Cannot infer access from layout!");
    }
}

CommandBuffer::ImageBarrierBuilder::ImageBarrierBuilder(BarrierBuilder& builder) : builder(builder) {
    imageBarrier.subresourceRange = vk::ImageSubresourceRange {
        .aspectMask = vk::ImageAspectFlagBits::eColor,
        .baseMipLevel = 0,
        .levelCount = vk::RemainingMipLevels,
        .baseArrayLayer = 0,
        .layerCount = vk::RemainingArrayLayers,
    };
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::SetImage(const Texture::Ref& texture) {
    imageBarrier.image = texture->GetImage();
    return *this;
}
CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::SetImage(const vk::Image& image) {
    imageBarrier.image = image;
    return *this;
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::SetAspect(vk::ImageAspectFlags aspect) {
    imageBarrier.subresourceRange.aspectMask = aspect;
    return *this;
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::SetMipLevels(uint32_t base, uint32_t count) {
    imageBarrier.subresourceRange.baseMipLevel = base;
    imageBarrier.subresourceRange.levelCount = count;
    return *this;
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::SetArrayLayers(uint32_t base, uint32_t count) {
    imageBarrier.subresourceRange.baseArrayLayer = base;
    imageBarrier.subresourceRange.layerCount = count;
    return *this;
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::SetLayout(vk::ImageLayout from, vk::ImageLayout to) {
    imageBarrier.oldLayout = from;
    imageBarrier.newLayout = to;
    return *this;
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::SetQueues(uint32_t srcQueueFamily, uint32_t dstQueueFamily) {
    imageBarrier.srcQueueFamilyIndex = srcQueueFamily;
    imageBarrier.dstQueueFamilyIndex = dstQueueFamily;
    return *this;
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::SetStages(vk::PipelineStageFlags2 src, vk::PipelineStageFlags2 dst) {
    imageBarrier.srcStageMask = src;
    imageBarrier.dstStageMask = dst;
    return *this;
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::SetAccess(vk::AccessFlags2 src, vk::AccessFlags2 dst) {
    imageBarrier.srcAccessMask = src;
    imageBarrier.dstAccessMask = dst;
    return *this;
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::InferStages() {
    bool srcAsDst = shouldInferSrcStageFromDstLayout(imageBarrier.oldLayout, imageBarrier.newLayout);
    imageBarrier.srcStageMask = inferStageFromLayout(srcAsDst ? imageBarrier.newLayout : imageBarrier.oldLayout);
    imageBarrier.dstStageMask = inferStageFromLayout(imageBarrier.newLayout);
    return *this;
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::InferAccess() {
    bool srcAsDst = shouldInferSrcStageFromDstLayout(imageBarrier.oldLayout, imageBarrier.newLayout);
    imageBarrier.srcAccessMask = inferAccessFromLayout(srcAsDst ? imageBarrier.newLayout : imageBarrier.oldLayout);
    imageBarrier.dstAccessMask = inferAccessFromLayout(imageBarrier.newLayout);
    return *this;
}

CommandBuffer::ImageBarrierBuilder& CommandBuffer::ImageBarrierBuilder::InferStagesAndAccess() {
    InferStages();
    InferAccess();
    return *this;
}

CommandBuffer::BarrierBuilder& CommandBuffer::ImageBarrierBuilder::FinishImageBarrier() {
    builder.addImageBarrier(std::move(imageBarrier));
    return builder;
}

// BufferCopy Builder
CommandBuffer::BufferCopyBuilder::BufferCopyBuilder(CommandBuffer& commandBuffer, Buffer::Ref from, Buffer::Ref to)
    : commandBuffer(commandBuffer), from(std::move(from)), to(std::move(to)) { }

CommandBuffer::BufferCopyBuilder& CommandBuffer::BufferCopyBuilder::SetBuffers(Buffer::Ref from, Buffer::Ref to) {
    from = std::move(from);
    to = std::move(to);
    return *this;
}
CommandBuffer::BufferCopyBuilder& CommandBuffer::BufferCopyBuilder::AddRegion(vk::DeviceSize fromOffset, vk::DeviceSize toOffset, vk::DeviceSize size) {
    regions.emplace_back(vk::BufferCopy {
        .srcOffset = fromOffset,
        .dstOffset = toOffset,
        .size = size,
    });
    return *this;
}

CommandBuffer& CommandBuffer::BufferCopyBuilder::FinishBufferCopy() {
    if (regions.empty()) {
        regions.emplace_back(vk::BufferCopy {
            .srcOffset = 0,
            .dstOffset = 0,
            .size = from->GetSize(),
        });
    }
    commandBuffer.copyBuffer(from->GetBuffer(), to->GetBuffer(), regions);
    return commandBuffer;
}

// Image Blit Builder
CommandBuffer::ImageBlitBuilder::ImageBlitBuilder(CommandBuffer& commandBuffer)
    : commandBuffer(commandBuffer) {
    srcLayout = vk::ImageLayout::eTransferSrcOptimal;
    dstLayout = vk::ImageLayout::eTransferDstOptimal;
    filter = vk::Filter::eNearest;
}

CommandBuffer::ImageBlitBuilder& CommandBuffer::ImageBlitBuilder::SetSrc(vk::Image src, vk::ImageLayout layout) {
    this->src = src;
    srcLayout = layout;
    return *this;
}
CommandBuffer::ImageBlitBuilder& CommandBuffer::ImageBlitBuilder::SetSrc(const vk::raii::Image& src, vk::ImageLayout layout) {
    this->src = *src;
    srcLayout = layout;
    return *this;
}
CommandBuffer::ImageBlitBuilder& CommandBuffer::ImageBlitBuilder::SetSrc(const Texture::Ref& src, vk::ImageLayout layout) {
    this->src = *src->GetImage();
    srcLayout = layout;
    srcSize.x = static_cast<int32_t>(src->GetExtent().width);
    srcSize.y = static_cast<int32_t>(src->GetExtent().height);
    srcSize.z = static_cast<int32_t>(src->GetExtent().depth);
    return *this;
}

CommandBuffer::ImageBlitBuilder& CommandBuffer::ImageBlitBuilder::SetDst(vk::Image dst, vk::ImageLayout layout) {
    this->dst = dst;
    dstLayout = layout;
    return *this;
}
CommandBuffer::ImageBlitBuilder& CommandBuffer::ImageBlitBuilder::SetDst(vk::raii::Image& dst, vk::ImageLayout layout) {
    this->dst = *dst;
    dstLayout = layout;
    return *this;
}
CommandBuffer::ImageBlitBuilder& CommandBuffer::ImageBlitBuilder::SetDst(Texture::Ref& dst, vk::ImageLayout layout) {
    this->dst = *dst->GetImage();
    dstLayout = layout;
    dstSize.x = static_cast<int32_t>(dst->GetExtent().width);
    dstSize.y = static_cast<int32_t>(dst->GetExtent().height);
    dstSize.z = static_cast<int32_t>(dst->GetExtent().depth);
    return *this;
}

CommandBuffer::ImageBlitRegionBuilder CommandBuffer::ImageBlitBuilder::AddRegion() {
    return ImageBlitRegionBuilder(*this);
}

CommandBuffer::ImageBlitBuilder& CommandBuffer::ImageBlitBuilder::SetFullColorRegion(vk::Extent3D extent) {
    vk::Offset3D offset2;
    if (extent.width != 0 || extent.height != 0 || extent.depth != 0) {
        offset2.x = static_cast<int32_t>(extent.width);
        offset2.y = static_cast<int32_t>(extent.height);
        offset2.z = static_cast<int32_t>(extent.depth);
    } else if (dstSize.x != 0 || dstSize.y != 0 || dstSize.z != 0) {
        offset2 = dstSize;
    } else {
        offset2 = srcSize;
    }

    regions.emplace_back(vk::ImageBlit {
        .srcSubresource = vk::ImageSubresourceLayers {
            .aspectMask = vk::ImageAspectFlagBits::eColor,
            .mipLevel = 0,
            .baseArrayLayer = 0,
            .layerCount = 1,
        },
        .srcOffsets = std::array {
            vk::Offset3D { .x = 0, .y = 0, .z = 0 },
            offset2,
        },
        .dstSubresource = vk::ImageSubresourceLayers {
            .aspectMask = vk::ImageAspectFlagBits::eColor,
            .mipLevel = 0,
            .baseArrayLayer = 0,
            .layerCount = 1,
        },
        .dstOffsets = std::array {
            vk::Offset3D { .x = 0, .y = 0, .z = 0 },
            offset2,
        },
    });

    return *this;
}

CommandBuffer::ImageBlitBuilder& CommandBuffer::ImageBlitBuilder::SetFilter(vk::Filter filter) {
    this->filter = filter;
    return *this;
}

CommandBuffer& CommandBuffer::ImageBlitBuilder::FinishImageBlit() {
    commandBuffer.blitImage(
        src,
        srcLayout,
        dst,
        dstLayout,
        regions,
        filter);
    return commandBuffer;
}

void CommandBuffer::ImageBlitBuilder::addRegion(vk::ImageBlit blit) {
    regions.emplace_back(blit);
}

// Image Blit Region Builder
CommandBuffer::ImageBlitRegionBuilder::ImageBlitRegionBuilder(ImageBlitBuilder& blitBuilder)
    : blitBuilder(blitBuilder) {
    srcSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
    srcSubresource.layerCount = 1;

    dstSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
    dstSubresource.layerCount = 1;
}

CommandBuffer::ImageBlitSubresourceBuilder CommandBuffer::ImageBlitRegionBuilder::SetSubresource() {
    return ImageBlitSubresourceBuilder(*this);
}
CommandBuffer::ImageBlitRegionBuilder& CommandBuffer::ImageBlitRegionBuilder::SetSrcOffsets(vk::Offset3D p1, vk::Offset3D p2) {
    srcOffsets[0] = p1;
    srcOffsets[1] = p2;
    return *this;
}
CommandBuffer::ImageBlitRegionBuilder& CommandBuffer::ImageBlitRegionBuilder::SetDstOffsets(vk::Offset3D p1, vk::Offset3D p2) {
    dstOffsets[0] = p1;
    dstOffsets[1] = p2;
    return *this;
}

CommandBuffer::ImageBlitRegionBuilder& CommandBuffer::ImageBlitRegionBuilder::SetOffsetsAsExtent(vk::Extent3D extent) {
    srcOffsets[0] = { .x = 0, .y = 0, .z = 0};
    srcOffsets[1].x = static_cast<int32_t>(extent.width);
    srcOffsets[1].y = static_cast<int32_t>(extent.height);
    srcOffsets[1].z = static_cast<int32_t>(extent.depth);

    dstOffsets[0] = { .x = 0, .y = 0, .z = 0};
    dstOffsets[1].x = static_cast<int32_t>(extent.width);
    dstOffsets[1].y = static_cast<int32_t>(extent.height);
    dstOffsets[1].z = static_cast<int32_t>(extent.depth);

    return *this;
}

CommandBuffer::ImageBlitRegionBuilder& CommandBuffer::ImageBlitRegionBuilder::SetFullOffsets() {
    srcOffsets[0] = { .x = 0, .y = 0, .z = 0};
    srcOffsets[1] = blitBuilder.srcSize;
    dstOffsets[0] = { .x = 0, .y = 0, .z = 0};
    dstOffsets[1] = blitBuilder.dstSize;
    return *this;
}

CommandBuffer::ImageBlitBuilder& CommandBuffer::ImageBlitRegionBuilder::FinishRegion() {
    blitBuilder.addRegion(vk::ImageBlit {
        .srcSubresource = srcSubresource,
        .srcOffsets = srcOffsets,
        .dstSubresource = dstSubresource,
        .dstOffsets = dstOffsets,
    });
    return blitBuilder;
}

// Image Blit Subresource Builder
CommandBuffer::ImageBlitSubresourceBuilder::ImageBlitSubresourceBuilder(ImageBlitRegionBuilder& blitRegionBuilder)
    : blitRegionBuilder(blitRegionBuilder) { }

CommandBuffer::ImageBlitSubresourceBuilder& CommandBuffer::ImageBlitSubresourceBuilder::SetAspect(vk::ImageAspectFlags aspect) {
    blitRegionBuilder.srcSubresource.aspectMask = aspect;
    blitRegionBuilder.dstSubresource.aspectMask = aspect;
    return *this;
}
CommandBuffer::ImageBlitSubresourceBuilder& CommandBuffer::ImageBlitSubresourceBuilder::SetMipLevel(uint32_t fromAndTo) {
    blitRegionBuilder.srcSubresource.mipLevel = fromAndTo;
    blitRegionBuilder.dstSubresource.mipLevel = fromAndTo;
    return *this;
}
CommandBuffer::ImageBlitSubresourceBuilder& CommandBuffer::ImageBlitSubresourceBuilder::SetMipLevel(uint32_t from, uint32_t to) {
    blitRegionBuilder.srcSubresource.mipLevel = from;
    blitRegionBuilder.dstSubresource.mipLevel = to;
    return *this;
}
CommandBuffer::ImageBlitSubresourceBuilder& CommandBuffer::ImageBlitSubresourceBuilder::SetBaseArrayLayer(uint32_t fromAndTo) {
    blitRegionBuilder.srcSubresource.baseArrayLayer = fromAndTo;
    blitRegionBuilder.dstSubresource.baseArrayLayer = fromAndTo;
    return *this;
}
CommandBuffer::ImageBlitSubresourceBuilder& CommandBuffer::ImageBlitSubresourceBuilder::SetBaseArrayLayer(uint32_t from, uint32_t to) {
    blitRegionBuilder.srcSubresource.baseArrayLayer = from;
    blitRegionBuilder.dstSubresource.baseArrayLayer = to;
    return *this;
}
CommandBuffer::ImageBlitSubresourceBuilder& CommandBuffer::ImageBlitSubresourceBuilder::SetLayerCount(uint32_t layerCount) {
    blitRegionBuilder.srcSubresource.layerCount = layerCount;
    blitRegionBuilder.dstSubresource.layerCount = layerCount;
    return *this;
}

CommandBuffer::ImageBlitRegionBuilder& CommandBuffer::ImageBlitSubresourceBuilder::FinishSubresource() {
    return blitRegionBuilder;
}

// Image To Buffer Copy Builder
CommandBuffer::ImageToBufferCopyBuilder::ImageToBufferCopyBuilder(CommandBuffer& commandBuffer)
    : commandBuffer(commandBuffer) {
    srcLayout = vk::ImageLayout::eTransferSrcOptimal;
}

CommandBuffer::ImageToBufferCopyBuilder& CommandBuffer::ImageToBufferCopyBuilder::SetSrc(vk::Image src, vk::ImageLayout layout) {
    this->src = src;
    srcLayout = layout;
    return *this;
}
CommandBuffer::ImageToBufferCopyBuilder& CommandBuffer::ImageToBufferCopyBuilder::SetSrc(const vk::raii::Image& src, vk::ImageLayout layout) {
    this->src = *src;
    srcLayout = layout;
    return *this;
}
CommandBuffer::ImageToBufferCopyBuilder& CommandBuffer::ImageToBufferCopyBuilder::SetSrc(const Texture::Ref& src, vk::ImageLayout layout) {
    this->src = *src->GetImage();
    srcLayout = layout;
    srcSize = src->GetExtent();
    return *this;
}

CommandBuffer::ImageToBufferCopyBuilder& CommandBuffer::ImageToBufferCopyBuilder::SetDst(const Buffer::Ref& dst) {
    this->dst = dst;
    return *this;
}

CommandBuffer::ImageToBufferCopyRegionBuilder CommandBuffer::ImageToBufferCopyBuilder::AddRegion() {
    return ImageToBufferCopyRegionBuilder(*this);
}

CommandBuffer::ImageToBufferCopyBuilder& CommandBuffer::ImageToBufferCopyBuilder::SetFullColorRegion(vk::Extent3D extent) {
    if (extent.width == 0 && extent.height == 0 && extent.depth == 0) {
        extent = srcSize;
    }

    regions.emplace_back(vk::BufferImageCopy {
        .bufferOffset = 0,
        .bufferRowLength = 0,
        .bufferImageHeight = 0,
        .imageSubresource = vk::ImageSubresourceLayers {
            .aspectMask = vk::ImageAspectFlagBits::eColor,
            .mipLevel = 0,
            .baseArrayLayer = 0,
            .layerCount = 1,
        },
        .imageOffset = { .x = 0, .y = 0, .z = 0 },
        .imageExtent = extent,
    });

    return *this;
}

CommandBuffer& CommandBuffer::ImageToBufferCopyBuilder::FinishImageToBufferCopy() {
    commandBuffer.copyImageToBuffer(
        src,
        srcLayout,
        dst->GetBuffer(),
        regions);
    return commandBuffer;
}

void CommandBuffer::ImageToBufferCopyBuilder::addRegion(vk::BufferImageCopy region) {
    regions.emplace_back(region);
}

// Image To Buffer Copy Region Builder
CommandBuffer::ImageToBufferCopyRegionBuilder::ImageToBufferCopyRegionBuilder(ImageToBufferCopyBuilder& imageToBufferCopyBuilder)
    : imageToBufferCopyBuilder(imageToBufferCopyBuilder) {
    bufferImageCopy.imageSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
    bufferImageCopy.imageSubresource.layerCount = 1;
}

CommandBuffer::ImageToBufferCopyRegionBuilder& CommandBuffer::ImageToBufferCopyRegionBuilder::SetSrcRegion(vk::Offset3D offset, vk::Extent3D extent) {
    bufferImageCopy.imageOffset = offset;
    bufferImageCopy.imageExtent = extent;
    return *this;
}

CommandBuffer::ImageToBufferCopyRegionBuilder& CommandBuffer::ImageToBufferCopyRegionBuilder::SetDstOffset(vk::DeviceSize offset) {
    bufferImageCopy.bufferOffset = offset;
    return *this;
}

CommandBuffer::ImageToBufferCopyRegionBuilder& CommandBuffer::ImageToBufferCopyRegionBuilder::SetDstAddressing(uint32_t rowLength, uint32_t imageHeight) {
    bufferImageCopy.bufferRowLength = rowLength;
    bufferImageCopy.bufferImageHeight = imageHeight;
    return *this;
}

CommandBuffer::ImageToBufferCopyRegionBuilder& CommandBuffer::ImageToBufferCopyRegionBuilder::SetFullRegion() {
    bufferImageCopy.imageOffset = { .x = 0, .y = 0, .z = 0 };
    bufferImageCopy.imageExtent = imageToBufferCopyBuilder.srcSize;
    return *this;
}

CommandBuffer::ImageToBufferCopyRegionBuilder& CommandBuffer::ImageToBufferCopyRegionBuilder::SetAspect(vk::ImageAspectFlags aspect) {
    bufferImageCopy.imageSubresource.aspectMask = aspect;
    return *this;
}

CommandBuffer::ImageToBufferCopyRegionBuilder& CommandBuffer::ImageToBufferCopyRegionBuilder::SetMipLevel(uint32_t mipLevel) {
    bufferImageCopy.imageSubresource.mipLevel = mipLevel;
    return *this;
}

CommandBuffer::ImageToBufferCopyRegionBuilder& CommandBuffer::ImageToBufferCopyRegionBuilder::SetBaseArrayLayer(uint32_t baseArrayLayer) {
    bufferImageCopy.imageSubresource.baseArrayLayer = baseArrayLayer;
    return *this;
}

CommandBuffer::ImageToBufferCopyRegionBuilder& CommandBuffer::ImageToBufferCopyRegionBuilder::SetLayerCount(uint32_t layerCount) {
    bufferImageCopy.imageSubresource.layerCount = layerCount;
    return *this;
}

CommandBuffer::ImageToBufferCopyBuilder& CommandBuffer::ImageToBufferCopyRegionBuilder::FinishRegion() {
    imageToBufferCopyBuilder.addRegion(bufferImageCopy);
    return imageToBufferCopyBuilder;
}

// Rendering Builder
CommandBuffer::RenderingBuilder::RenderingBuilder(CommandBuffer& commandBuffer) : commandBuffer(commandBuffer) { }

CommandBuffer::RenderingBuilder& CommandBuffer::RenderingBuilder::SetRenderArea(vk::Offset2D offset, vk::Extent2D extent) {
    areaInfo = vk::Rect2D {
        .offset = offset,
        .extent = extent,
    };
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder CommandBuffer::RenderingBuilder::AddColorAttachment() {
    return RenderingAttachmentBuilder(*this, [](RenderingBuilder& this_, vk::RenderingAttachmentInfo attachmentInfo) {
        this_.colorInfos.emplace_back(std::move(attachmentInfo));
    });
}

CommandBuffer::RenderingAttachmentBuilder CommandBuffer::RenderingBuilder::SetDepthAttachment() {
    return RenderingAttachmentBuilder(*this, [](RenderingBuilder& this_, vk::RenderingAttachmentInfo attachmentInfo) {
        this_.depthInfo = std::move(attachmentInfo);
    });
}

CommandBuffer::RenderingAttachmentBuilder CommandBuffer::RenderingBuilder::SetStencilAttachment() {
    return RenderingAttachmentBuilder(*this, [](RenderingBuilder& this_, vk::RenderingAttachmentInfo attachmentInfo) {
        this_.stencilInfo = std::move(attachmentInfo);
    });
}

CommandBuffer::RenderingBuilder& CommandBuffer::RenderingBuilder::SetColorAttachmentSimple(const TextureView::Ref& view) {
    return SetColorAttachmentSimple(view->GetImageView());
}

CommandBuffer::RenderingBuilder& CommandBuffer::RenderingBuilder::SetColorAttachmentSimple(const vk::raii::ImageView& view) {
    colorInfos.emplace_back(vk::RenderingAttachmentInfo {
        .imageView = view,
        .imageLayout = vk::ImageLayout::eColorAttachmentOptimal,
        .loadOp = vk::AttachmentLoadOp::eClear,
        .storeOp = vk::AttachmentStoreOp::eStore,
        .clearValue = vk::ClearColorValue(0.0f, 0.0f, 0.0f, 1.0f),
    });
    return *this;
}

CommandBuffer::RenderingBuilder& CommandBuffer::RenderingBuilder::SetDepthAttachmentSimple(const TextureView::Ref& view, bool clear) {
    return SetDepthAttachmentSimple(view->GetImageView(), clear);
}

CommandBuffer::RenderingBuilder& CommandBuffer::RenderingBuilder::SetDepthAttachmentSimple(const vk::raii::ImageView& view, bool clear) {
    depthInfo = vk::RenderingAttachmentInfo {
        .imageView = view,
        .imageLayout = vk::ImageLayout::eDepthAttachmentOptimal,
        .loadOp = clear ? vk::AttachmentLoadOp::eClear : vk::AttachmentLoadOp::eLoad,
        .storeOp = vk::AttachmentStoreOp::eDontCare,
        .clearValue = vk::ClearDepthStencilValue(1.0f, 0),
    };
    return *this;
}

void CommandBuffer::RenderingBuilder::setRenderExtentIfEmpty(vk::Extent2D extent) {
    if (areaInfo.has_value()) return;
    areaInfo = vk::Rect2D {
        .offset = vk::Offset2D(0, 0),
        .extent = extent,
    };
}

CommandBuffer& CommandBuffer::RenderingBuilder::FinishBeginRendering() {
    commandBuffer.beginRendering(vk::RenderingInfo {
        .renderArea = areaInfo.value(),
        .layerCount = 1,
        .viewMask = 0,
        .colorAttachmentCount = static_cast<uint32_t>(colorInfos.size()),
        .pColorAttachments = colorInfos.data(),
        .pDepthAttachment = depthInfo.has_value() ? &depthInfo.value() : nullptr,
        .pStencilAttachment = stencilInfo.has_value() ? &stencilInfo.value() : nullptr,
    });
    return commandBuffer;
}

// Rendering Attachment Builder
CommandBuffer::RenderingAttachmentBuilder::RenderingAttachmentBuilder(RenderingBuilder& builder, std::function<void(RenderingBuilder& builder, vk::RenderingAttachmentInfo info)> callback)
    : builder(builder), callback(std::move(callback)) {
    attachmentInfo.imageLayout = vk::ImageLayout::eColorAttachmentOptimal;
    attachmentInfo.resolveImageLayout = vk::ImageLayout::eColorAttachmentOptimal;
    attachmentInfo.loadOp = vk::AttachmentLoadOp::eClear;
    attachmentInfo.storeOp = vk::AttachmentStoreOp::eStore;
    attachmentInfo.clearValue = vk::ClearColorValue(0.0f, 0.0f, 0.0f, 1.0f);
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::SetView(const TextureView::Ref& view) {
    attachmentInfo.imageView = view->GetImageView();
    builder.setRenderExtentIfEmpty(vk::Extent2D(view->GetTexture()->GetExtent().width, view->GetTexture()->GetExtent().height));
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::SetView(const vk::raii::ImageView& view) {
    attachmentInfo.imageView = view;
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::SetImageLayout(vk::ImageLayout imageLayout) {
    attachmentInfo.imageLayout = imageLayout;
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::SetResolveMode(vk::ResolveModeFlagBits resolveMode) {
    attachmentInfo.resolveMode = resolveMode;
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::SetResolveView(const TextureView::Ref& resolveView) {
    attachmentInfo.resolveImageView = resolveView->GetImageView();
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::SetResolveView(const vk::raii::ImageView& resolveView) {
    attachmentInfo.resolveImageView = resolveView;
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::SetResolveImageLayout(vk::ImageLayout resolveImageLayout) {
    attachmentInfo.resolveImageLayout = resolveImageLayout;
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::EnableMultisample(const TextureView::Ref& resolveView) {
    attachmentInfo.resolveMode = vk::ResolveModeFlagBits::eAverage;
    attachmentInfo.resolveImageView = resolveView->GetImageView();
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::EnableMultisample(const vk::raii::ImageView& resolveView) {
    attachmentInfo.resolveMode = vk::ResolveModeFlagBits::eAverage;
    attachmentInfo.resolveImageView = resolveView;
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::SetOps(vk::AttachmentLoadOp loadOp, vk::AttachmentStoreOp storeOp) {
    attachmentInfo.loadOp = loadOp;
    attachmentInfo.storeOp = storeOp;
    return *this;
}

CommandBuffer::RenderingAttachmentBuilder& CommandBuffer::RenderingAttachmentBuilder::SetClearValue(vk::ClearValue clearValue) {
    attachmentInfo.clearValue = clearValue;
    return *this;
}

CommandBuffer::RenderingBuilder& CommandBuffer::RenderingAttachmentBuilder::FinishAttachment() {
    callback(builder, std::move(attachmentInfo));
    return builder;
}
