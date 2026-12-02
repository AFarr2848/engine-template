#pragma once
#include <assimp/mesh.h>
#include <assimp/scene.h>
#include <glm/ext/matrix_float4x4.hpp>
namespace Fe::Engine {
class Mesh;
class MeshLoader {
 public:
  std::vector<Mesh> loadMap(const std::string& path);

 private:
  void loadModel();

  Mesh processMesh(aiMesh* mesh,
                   const aiScene* scene,
                   const glm::mat4 transform);
  void processNode(aiNode* node,
                   const aiScene* scene,
                   glm::mat4 parentTransform,
                   std::vector<Mesh>& meshes);
  glm::mat4 assimpToGlm(aiMatrix4x4 a);
};
}  // namespace Fe::Engine
