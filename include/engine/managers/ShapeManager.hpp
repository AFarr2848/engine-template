#pragma once
#include "engine/Shapes.hpp"

namespace Fe::Engine {
class ShapeManager {
 public:
  ShapeManager() {};

  uint32_t addShape(Shape shape);
  Shape& getShape(uint32_t index);

 private:
  std::vector<Shape> shapes;
};
}  // namespace Fe::Engine
