
#include "engine/managers/ShapeManager.hpp"
#include <cstdint>
using namespace Fe::Engine;
uint32_t ShapeManager::addShape(Shape shape) {
  shapes.push_back(shape);
  return shapes.size() - 1;
};

Shape& ShapeManager::getShape(uint32_t index) {
  return shapes.at(index);
}
