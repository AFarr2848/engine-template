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
  uint64_t addressBufferAddress;
  uint32_t transformIndex;
  uint32_t vertexOffset;
  uint32_t imageIndex;
  uint32_t numLights;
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
  uint32_t textureIndex;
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

  // lighting params
  float ambientStrength;
  float diffuseStrength;
  float specularStrength;
  float attConstant;
  float attLinear;
  float attQuadratic;
};

struct FrameContext {
  float deltaTime;
  float totalTime;
  uint64_t frameIndex;
  uint64_t screenWidth;
  uint64_t screenHeight;
};

enum LightType : int32_t { POINTLIGHT, SPOTLIGHT, DIRLIGHT };

struct alignas(16) Light {
  glm::vec3 pos;
  float param1 = 0;
  glm::vec3 dir;
  float param2 = 0;
  glm::vec3 color;
  float param3 = 0;
  int32_t type;
};

}  // namespace Fe::Engine
