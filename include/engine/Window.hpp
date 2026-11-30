#pragma once
#include <GLFW/glfw3.h>
#include "engine/Engine.hpp"
namespace Fe::Engine {

class Engine;

class Window {
 public:
  Window(InputHelper& inputHelper) : inputHelper(inputHelper) {};

  void init();

  GLFWwindow* window;

 private:
  void initWindow();
  void pollEvents();
  bool shouldClose() const;
  void mouseMoved(float, float);
  void resetMouse();

  static void toggleFullscreen(GLFWwindow* window);

  InputHelper& inputHelper;

  static void GLFWMouseCallback(GLFWwindow*, double, double);
  static void GLFWKeyCallback(GLFWwindow* win,
                              int key,
                              int scancode,
                              int action,
                              int mods);
};
}  // namespace Fe::Engine
