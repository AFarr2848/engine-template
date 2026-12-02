#include "engine/managers/BufferManager.hpp"
#include <cstdint>
#include <glm/ext/matrix_float4x4.hpp>
#include <vulkan/vulkan.hpp>
#include "Config.hpp"
#include "engine/Structs.hpp"
#include "engine/Timing.hpp"
#include "engine/VulkanContext.hpp"
#include "vulkan/vulkan.hpp"
using namespace Fe::Engine;

void BufferManager::createLightBuffer() {
  ctx.createBuffer(MAX_LIGHTS * sizeof(Light),
                   vk::BufferUsageFlagBits::eStorageBuffer |
                       vk::BufferUsageFlagBits::eShaderDeviceAddress |
                       vk::BufferUsageFlagBits::eTransferDst,
                   vk::MemoryPropertyFlagBits::eDeviceLocal,
                   {.flags = vk::MemoryAllocateFlagBits::eDeviceAddress},
                   lightBuffer, lightBufferMemory);
  lightBufferAddress = ctx.device.getBufferAddress({.buffer = lightBuffer});
}

void BufferManager::updateLightBuffer(std::vector<Light>& lights) {
  uploadData(lights.data(), sizeof(Light) * lights.size(), lightBuffer);
}

void BufferManager::createStagingBuffer() {
  ctx.createBuffer(stagingBufferSize, vk::BufferUsageFlagBits::eTransferSrc,
                   vk::MemoryPropertyFlagBits::eHostVisible |
                       vk::MemoryPropertyFlagBits::eHostCoherent,
                   {}, stagingBuffer, stagingBufferMemory);
}

void BufferManager::createDeviceAddressBuffer() {
  std::vector<uint64_t> bufferAddresses = {
      meshBufferAddress, transformBufferAddress, worldBufferAddress,
      lightBufferAddress};

  ctx.createBuffer(sizeof(uint64_t) * bufferAddresses.size(),
                   vk::BufferUsageFlagBits::eStorageBuffer |
                       vk::BufferUsageFlagBits::eShaderDeviceAddress |
                       vk::BufferUsageFlagBits::eTransferDst,
                   vk::MemoryPropertyFlagBits::eDeviceLocal,
                   {.flags = vk::MemoryAllocateFlagBits::eDeviceAddress},
                   deviceAddressBuffer, deviceAddressBufferMemory);

  uploadData(bufferAddresses.data(), sizeof(uint64_t) * bufferAddresses.size(),
             deviceAddressBuffer);

  deviceAddressBufferAddress =
      ctx.device.getBufferAddress({.buffer = deviceAddressBuffer});
}

void BufferManager::createWorldBuffer() {
  ctx.createBuffer(sizeof(WorldData),
                   vk::BufferUsageFlagBits::eStorageBuffer |
                       vk::BufferUsageFlagBits::eShaderDeviceAddress,
                   vk::MemoryPropertyFlagBits::eDeviceLocal |
                       vk::MemoryPropertyFlagBits::eHostVisible |
                       vk::MemoryPropertyFlagBits::eHostCoherent,
                   {.flags = vk::MemoryAllocateFlagBits::eDeviceAddress},
                   worldBuffer, worldBufferMemory);
  worldBufferAddress = ctx.device.getBufferAddress({.buffer = worldBuffer});
}

void BufferManager::updateWorldBuffer(WorldData worldData) {
  // Check if memcpy works properly
  static_assert(std::is_trivially_copyable<WorldData>::value,
                "fe_WorldData is not safely copyable with memcpy!");

  void* data = ctx.device.mapMemory2({
      .memory = worldBufferMemory,
      .offset = 0,
      .size = sizeof(WorldData),
  });

  // literally just copy it in because it's eHostVisible and eDeviceLocal
  memcpy(data, &worldData, sizeof(WorldData));

  ctx.device.unmapMemory2({.memory = worldBufferMemory});
}

void BufferManager::createTransformBuffer(size_t size) {
  ctx.createBuffer(size,
                   vk::BufferUsageFlagBits::eStorageBuffer |
                       vk::BufferUsageFlagBits::eShaderDeviceAddress |
                       vk::BufferUsageFlagBits::eTransferDst,
                   vk::MemoryPropertyFlagBits::eDeviceLocal,
                   {.flags = vk::MemoryAllocateFlagBits::eDeviceAddress},
                   transformBuffer, transformBufferMemory);
  transformBufferAddress =
      ctx.device.getBufferAddress({.buffer = transformBuffer});
}

void BufferManager::updateTransformBuffer(std::vector<glm::mat4>& transforms) {
  uploadData(transforms.data(), sizeof(glm::mat4) * transforms.size(),
             transformBuffer);
}

void BufferManager::createMeshBuffer(std::vector<Vertex> vertices,
                                     std::vector<uint32_t> indices) {
  verticesSize = sizeof(vertices[0]) * vertices.size();
  indicesSize = sizeof(indices[0]) * indices.size();

  ctx.createBuffer(verticesSize + indicesSize,
                   vk::BufferUsageFlagBits::eShaderDeviceAddress |
                       vk::BufferUsageFlagBits::eIndexBuffer |
                       vk::BufferUsageFlagBits::eStorageBuffer |
                       vk::BufferUsageFlagBits::eTransferDst,
                   vk::MemoryPropertyFlagBits::eDeviceLocal,
                   {.flags = vk::MemoryAllocateFlagBits::eDeviceAddress},
                   meshBuffer, meshBufferMemory);

  uploadData(vertices.data(), indices.data(), verticesSize, indicesSize,
             meshBuffer);

  meshBufferAddress = ctx.device.getBufferAddress({.buffer = meshBuffer});
}

void BufferManager::uploadChunkedRange(const void* srcData,
                                       uint64_t totalSize,
                                       uint64_t dstBaseOffset,
                                       vk::Buffer dstBuffer) {
  if (totalSize == 0 || srcData == nullptr) {
    return;
  }

  const auto* srcBytes = static_cast<const uint8_t*>(srcData);
  uint64_t offset = 0;

  while (offset < totalSize) {
    uint64_t chunkSize = fmin(stagingBufferSize, totalSize - offset);

    void* mappedData = ctx.device.mapMemory2({
        .memory = stagingBufferMemory,
        .offset = 0,
        .size = chunkSize,
    });

    std::memcpy(mappedData, srcBytes + offset, static_cast<size_t>(chunkSize));
    ctx.device.unmapMemory2({.memory = stagingBufferMemory});

    vk::BufferCopy2 copyRegion{
        .srcOffset = 0,
        .dstOffset = dstBaseOffset + offset,
        .size = chunkSize,
    };

    vk::CopyBufferInfo2 copyInfo{
        .srcBuffer = stagingBuffer,
        .dstBuffer = dstBuffer,
        .regionCount = 1,
        .pRegions = &copyRegion,
    };

    auto cmd = tim.beginSingleTimeCommands();
    cmd->copyBuffer2(copyInfo);
    tim.endSingleTimeCommands(*cmd);

    offset += chunkSize;
  }
}

void BufferManager::uploadData(void* data,
                               uint64_t size,
                               vk::raii::Buffer& dstBuffer) {
  uploadChunkedRange(data, size, 0, *dstBuffer);
}

void BufferManager::uploadData(void* data1,
                               void* data2,
                               uint64_t size1,
                               uint64_t size2,
                               vk::raii::Buffer& dstBuffer) {
  uploadChunkedRange(data1, size1, 0, *dstBuffer);
  uploadChunkedRange(data2, size2, size1, *dstBuffer);
}
