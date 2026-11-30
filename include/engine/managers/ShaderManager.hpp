#pragma once
#include <unordered_map>
namespace Fe::Engine {
class VulkanContext;
class TimingData;

class ShaderManager {
 public:
  ShaderManager(VulkanContext& ctx) : ctx(ctx) {}

  /**
   * @brief Loads a compiled shader and puts it in the shader registry
   *
   * @param name The name of the new shader module
   * @param filePath The path to the compiled shader
   * @param stage The shader's stage
   * @param texSetLayout the texture descriptor set layout
   */
  void loadShaderModule(const std::string& name,
                        const std::string& filePath,
                        vk::ShaderStageFlagBits stage,
                        vk::raii::DescriptorSetLayout& texSetLayout);

  vk::ShaderEXT getShader(const std::string& name);

 private:
  VulkanContext& ctx;
  std::unordered_map<std::string, vk::raii::ShaderEXT> shaderRegistry;
};
}  // namespace Fe::Engine
