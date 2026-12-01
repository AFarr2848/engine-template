#pragma once
#include <cstdint>
#include <map>
#include "engine/Structs.hpp"
namespace Fe::Engine {

class VulkanContext;
class TimingData;

class TextureManager {
 public:
  TextureManager(VulkanContext& ctx, TimingData& tim) : ctx(ctx), tim(tim) {};

  void addTextureFromColor(glm::vec3 color, std::string name);
  void loadTextures();

  uint32_t getTextureIndex(std::string str);

  vk::DescriptorSet texDscSet = nullptr;
  vk::raii::DescriptorSetLayout texSetLayout = nullptr;
  vk::raii::DescriptorPool texDscPool = nullptr;

 private:
  VulkanContext& ctx;
  TimingData& tim;

  std::map<std::string, Texture> textures;

  void createTexDscSetLayout();
  void createTexDscPool();
  void createTexDscSet();

  /**
   * @brief Adds a new texture to the descriptor set. The new texture must be
   * the last one in the textures map.
   *
   * @param tex The texture to add
   */
  void updateTexDscSet(Texture& tex);
  void createTextureSampler(Texture& tex);
  void createTextureImageView(Texture& tex);
  void createTextureImage(Texture& tex,
                          std::string path,
                          glm::vec3 defaultColor);

  void copyBufferToImage(vk::raii::CommandBuffer& cmd,
                         const vk::raii::Buffer& buffer,
                         vk::raii::Image& image,
                         uint32_t width,
                         uint32_t height);
};
}  // namespace Fe::Engine
