#pragma once
#include <cstdint>
#include <glm/glm.hpp>
#include <string>
namespace Fe::Engine {

struct Vertex {
  alignas(16) glm::vec3 pos;
  alignas(16) glm::vec3 normal;
  alignas(16) glm::vec2 uv;
};

struct PushConstants {
  uint64_t vertBufAddress;
  uint64_t transformBufAddress;
  uint64_t worldBufAddress;
  uint32_t transformIndex;
  uint32_t vertexOffset;
  uint32_t imageIndex;
};

struct Material {
  std::string shader;
  std::string texture;
};

struct DrawInfo {
  uint32_t indexCount;
  uint32_t indexOffset;
  uint32_t vertexOffset;
  uint32_t transformIndex;
  Material material;
};

struct Texture {
  std::string name;
  vk::raii::Image image = nullptr;
  vk::raii::DeviceMemory memory = nullptr;
  vk::raii::ImageView view = nullptr;
  vk::raii::Sampler sampler = nullptr;
};

struct WorldData {
  glm::mat4 view;
  glm::mat4 model;
  glm::mat4 proj;
  glm::vec3 cameraPos;
};

struct FrameContext {
  float deltaTime;
  float totalTime;
  uint64_t frameIndex;
  uint64_t screenWidth;
  uint64_t screenHeight;
};
}  // namespace Fe::Engine
