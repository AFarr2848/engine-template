// This has to handle:
//  - Uploading vertices and indices
//  - Choosing textures
//  - Input
//  - Configuring drawing settings
//  - Updating transforms
//
#include "engine/World.hpp"
#include "engine/Camera.hpp"
#include "engine/InputHelper.hpp"
#include "engine/Shapes.hpp"
#include "engine/Structs.hpp"

using namespace Fe::Engine;

uint32_t World::addShape(Shape shape, glm::mat4 transform, Material material) {
  shapes.push_back({{shape}, {material}});
  transforms.push_back(transform);
  return shapes.size() - 1;
}

void World::transformShapes() {}

void World::processInput(FrameContext frameContext) {
  if (inputHelper.isKeyDown('A')) {
    camera.processKeyboard(LEFT, frameContext.deltaTime);
  }
  if (inputHelper.isKeyDown('W'))
    camera.processKeyboard(FORWARD, frameContext.deltaTime);
  if (inputHelper.isKeyDown('D'))
    camera.processKeyboard(RIGHT, frameContext.deltaTime);
  if (inputHelper.isKeyDown('S'))
    camera.processKeyboard(BACKWARD, frameContext.deltaTime);

  if (inputHelper.isKeyDown(KEY_SPACE))
    camera.processKeyboard(UP, frameContext.deltaTime);
  if (inputHelper.isKeyDown(KEY_LEFT_CTRL))
    camera.processKeyboard(DOWN, frameContext.deltaTime);

  camera.ProcessMouseMovement(inputHelper.getMouseOffsets().x,
                              inputHelper.getMouseOffsets().y);
}

void World::prepareDraw(std::vector<Vertex>& vertices,
                        std::vector<uint32_t>& indices,
                        std::vector<DrawInfo>& drawInfos) {
  for (auto& pair : shapes) {
    drawInfos.push_back(
        {.indexCount = static_cast<uint32_t>(pair.first.indices.size()),
         .indexOffset = static_cast<uint32_t>(indices.size()),
         .vertexOffset = static_cast<uint32_t>(vertices.size()),
         .transformIndex = static_cast<uint32_t>(drawInfos.size()),
         .material = pair.second});

    vertices.insert(vertices.end(), pair.first.vertices.begin(),
                    pair.first.vertices.end());
    indices.insert(indices.end(), pair.first.indices.begin(),
                   pair.first.indices.end());
  }
}

std::vector<Light> World::getLightData() {
  std::vector<Light> lights = {};
  lights.push_back({
      .pos = glm::vec3(0.0f, 0.0f, 0.0f),
      .color = glm::vec3(5.0f, 5.0f, 5.0f),
      .type = LightType::POINTLIGHT,

  });
  return lights;
}

WorldData World::getWorldData(FrameContext frameContext) {
  WorldData worldData = {.view = camera.GetViewMatrix(),
                         .model = glm::mat4(1.0f),
                         .proj = glm::perspectiveZO(
                             glm::radians(45.0f),
                             static_cast<float>(frameContext.screenWidth) /
                                 static_cast<float>(frameContext.screenHeight),
                             1000.0f, 0.1f),
                         .cameraPos = camera.Position,

                         .ambientStrength = 0.1f,
                         .diffuseStrength = 1.0f,
                         .specularStrength = 0.5f,
                         .attConstant = 1.0f,
                         .attLinear = 0.09f,
                         .attQuadratic = 0.032f

  };
  worldData.proj[1][1] *= -1;

  return worldData;
}

void World::createShapes() {
  glm::mat4 id = glm::mat4(1.0f);

  addShape({Cube()}, id, {.shader = "triangle", .texture = "rainbow.png"});
  addShape({Cube()}, glm::translate(id, glm::vec3(2.0f, 2.0f, 2.0f)),
           {.shader = "normals", .texture = "red"});
  addShape(Icosphere(3), glm::translate(id, glm::vec3(-2.0f, -2.0f, -2.0f)),
           {.shader = "phong", .texture = "earth.png"});
  auto meshes = meshLoader.loadMap("assets/midtown/world.gltf");
  for (auto& mesh : meshes) {
    addShape(mesh, id, {.shader = "normals", .texture = "red"});
  }
}
