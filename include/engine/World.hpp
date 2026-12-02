#pragma once
#include "engine/Camera.hpp"
#include "engine/InputHelper.hpp"
#include "engine/MeshLoader.hpp"
#include "engine/Shapes.hpp"
#include "engine/Structs.hpp"
namespace Fe::Engine {

class Camera;
class FrameContext;

class World {
 public:
  World(InputHelper& inputHelper) : inputHelper(inputHelper) {}

  std::vector<glm::mat4> transforms;

  void init() { createShapes(); }

  uint32_t addShape(Shape shape, glm::mat4 transform, Material material);

  void transformShapes();

  void prepareDraw(std::vector<Vertex>& vertices,
                   std::vector<uint32_t>& indices,
                   std::vector<DrawInfo>& drawInfos);

  WorldData getWorldData(FrameContext frameContext);
  std::vector<Light> getLightData();

  void processInput(FrameContext frameContext);

 private:
  std::vector<std::pair<Shape, Material>> shapes;
  Camera camera;
  MeshLoader meshLoader;
  InputHelper& inputHelper;

  void createShapes();
};
}  // namespace Fe::Engine
