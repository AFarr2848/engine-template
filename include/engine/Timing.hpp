#pragma once
#include <cstdint>
namespace Fe::Engine {
class VulkanContext;
class Swapchain;
class VulkanEngine;

class TimingData {
 public:
  TimingData(VulkanContext& ctx, Swapchain& swp) : ctx(ctx), swp(swp) {};

  /**
   * @brief Init
   * @detail Should go last (?)
   */
  void init() {
    createCommandPool();
    createCommandBuffers();
    createSyncObjects();
  }

  uint64_t currentFrame = 1;
  uint32_t currentFrameInFlight = 0;
  float currentTime;
  float lastTime = -1;
  float deltaTime = 0;
  float timeSinceFPS = 0;
  int fpsCount = 0;

  // Bc the number of semaphores are based on the swapchain image count, which
  // isn't necessarily MAX_FRAMES_IN_FLIGHT
  uint32_t semaphoreIndex = 0;

  vk::raii::CommandPool commandPool = nullptr;

  vk::raii::Semaphore timelineSemaphore = nullptr;

  vk::raii::CommandBuffer& getCurrentCmdBuffer();
  vk::raii::Semaphore& getCurrentPresentCompleteSemaphore();
  vk::raii::Semaphore& getCurrentRenderFinishedSemaphore(uint32_t imageIndex);

  /**
   * @brief Increments currentFrame, currentFrameInFlight, and semaphoreIndex.
   * To be called once per frame.
   */
  void incrementTiming();

  std::unique_ptr<vk::raii::CommandBuffer> beginSingleTimeCommands();
  void endSingleTimeCommands(vk::raii::CommandBuffer& commandBuffer);

 private:
  VulkanContext& ctx;
  Swapchain& swp;

  std::vector<vk::raii::CommandBuffer> commandBuffers;
  std::vector<vk::raii::Semaphore> presentCompleteSemaphore;
  std::vector<vk::raii::Semaphore> renderFinishedSemaphore;

  void createCommandPool();
  void createCommandBuffers();
  void createSyncObjects();
};
}  // namespace Fe::Engine
