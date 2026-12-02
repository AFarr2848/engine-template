#pragma once

#include <cstdint>
#include <glm/ext/matrix_float4x4.hpp>
namespace Fe::Engine {
class TimingData;
class VulkanContext;
class Vertex;
class WorldData;
class Light;

class BufferManager {
 public:
  BufferManager(VulkanContext& ctx, TimingData& tim) : ctx(ctx), tim(tim) {}

  void createStagingBuffer();

  void createMeshBuffer(std::vector<Vertex> vertices,
                        std::vector<uint32_t> indices);

  void createTransformBuffer(size_t size);
  void updateTransformBuffer(std::vector<glm::mat4>& transforms);

  void createWorldBuffer();
  void updateWorldBuffer(WorldData data);

  void createDeviceAddressBuffer();

  void createLightBuffer();
  void updateLightBuffer(std::vector<Light>& lights);

  void uploadData(void* data, uint64_t size, vk::raii::Buffer& dstBuffer);
  void uploadData(void* data1,
                  void* data2,
                  uint64_t size1,
                  uint64_t size2,
                  vk::raii::Buffer& dstBuffer);

  // Contains vertices and indices
  uint64_t meshBufferAddress;
  vk::raii::Buffer meshBuffer = nullptr;

  // Contains transforms for shapes
  uint64_t transformBufferAddress;
  vk::raii::Buffer transformBuffer = nullptr;

  // Contains static world info per frame like camera
  uint64_t worldBufferAddress;
  vk::raii::Buffer worldBuffer = nullptr;

  // Contains device addresses for the other buffers
  uint64_t deviceAddressBufferAddress;
  vk::raii::Buffer deviceAddressBuffer = nullptr;

  uint64_t lightBufferAddress;
  vk::raii::Buffer lightBuffer = nullptr;

  vk::raii::Buffer stagingBuffer = nullptr;
  const uint32_t stagingBufferSize = 1024 * 1024 * 10;  // 10 MB

  vk::DeviceSize verticesSize;
  vk::DeviceSize indicesSize;

 private:
  VulkanContext& ctx;
  TimingData& tim;

  vk::raii::DeviceMemory meshBufferMemory = nullptr;
  vk::raii::DeviceMemory transformBufferMemory = nullptr;
  vk::raii::DeviceMemory worldBufferMemory = nullptr;
  vk::raii::DeviceMemory deviceAddressBufferMemory = nullptr;
  vk::raii::DeviceMemory stagingBufferMemory = nullptr;
  vk::raii::DeviceMemory lightBufferMemory = nullptr;

  void uploadChunkedRange(const void* srcData,
                          uint64_t totalSize,
                          uint64_t dstBaseOffset,
                          vk::Buffer dstBuffer);
};
}  // namespace Fe::Engine
