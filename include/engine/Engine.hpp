#pragma once

#include <cstdint>
#include <memory>
#include <vector>
#include "engine/Structs.hpp"

namespace Fe::Engine {

class Window;
class VulkanContext;
class TimingData;
class Swapchain;
class BufferManager;
class ShaderManager;
class World;
class InputHelper;
class TextureManager;

class Engine {
 public:
  Engine();
  ~Engine();

  // vroom
  void startEngine();
  void run();

 private:
  std::vector<DrawInfo> drawInfos = {};

  FrameContext frameContext;

  /**
   * @brief Handles timing, increments frame stuff, inits and submits the
   * command buffer, and calls buffer updates and command records
   */
  void drawFrame();

  void recordCommandBuffer(uint32_t imageIndex);

  /**
   * @brief Does all the BS to the command buffer that's required in absence of
   * a pipeline
   */
  void configCommandBuffer();

  // TODO: Move me

  std::unique_ptr<Window> win;
  std::unique_ptr<VulkanContext> ctx;
  std::unique_ptr<Swapchain> swp;
  std::unique_ptr<TimingData> tim;
  std::unique_ptr<ShaderManager> shaderMan;
  std::unique_ptr<BufferManager> bufferMan;
  std::unique_ptr<TextureManager> texMan;
  std::unique_ptr<World> world;
  std::unique_ptr<InputHelper> inputHelper;
};
}  // namespace Fe::Engine
