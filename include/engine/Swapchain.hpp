#pragma once
namespace Fe::Engine {
class VulkanContext;
class Window;
class Images;

class Swapchain {
 public:
  Swapchain(Window& win, VulkanContext& ctx)
      : win(win),
        ctx(ctx)

  {}

  /**
   * @brief Init
   * @details Requires ctx.init() and win.init() to be called
   */
  void init() {
    createSwapChain();
    createImageViews();
    createDepthImage();
  }

  void recreate();
  void cleanup();

  vk::Extent2D extent() const;

  std::vector<vk::Image> swapChainImages;
  std::vector<vk::raii::ImageView> swapChainImageViews;
  vk::Extent2D swapChainExtent;

  vk::raii::SwapchainKHR swapChain = nullptr;
  vk::SurfaceFormatKHR swapChainSurfaceFormat;

  vk::raii::Image depthImage = nullptr;
  vk::raii::ImageView depthImageView = nullptr;
  vk::raii::DeviceMemory depthImageMemory = nullptr;

  vk::SurfaceFormatKHR chooseSwapSurfaceFormat(
      const std::vector<vk::SurfaceFormatKHR>& availableFormats);

  uint32_t chooseSwapMinImageCount(
      vk::SurfaceCapabilitiesKHR const& surfaceCapabilities);

  vk::PresentModeKHR chooseSwapPresentMode(
      const std::vector<vk::PresentModeKHR>& availablePresentModes);

  void recreateSwapChain();

  void cleanupSwapChain();

  vk::Extent2D chooseSwapExtent(const vk::SurfaceCapabilitiesKHR& capabilities);

 private:
  VulkanContext& ctx;
  Window& win;

  void createSwapChain();
  void createImageViews();

  void createDepthImage();
};
}  // namespace Fe::Engine
