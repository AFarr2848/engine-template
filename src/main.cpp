
#include <iostream>
#include <stdexcept>
#include "engine/Engine.hpp"

using namespace Fe::Engine;

int main() {
  try {
    Engine engine{};
    engine.startEngine();
    engine.run();
  } catch (std::runtime_error e) {
    std::cerr << e.what() << std::endl;
  }
}
