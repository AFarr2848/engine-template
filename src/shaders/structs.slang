
struct Vertex {
  float3 position;
  float pad0;
  float3 normal;
  float pad1;
  float2 uv;
  float2 pad2;
};

struct WorldData {
  // camera and view params
  float4x4 view;
  float4x4 model;
  float4x4 proj;
  float3 cameraPos;

  // lighting params
  float ambientStrength;
  float diffuseStrength;
  float specularStrength;
  float attConstant;
  float attLinear;
  float attQuadratic;
};

struct Addresses {
  Vertex* vertexPtr;
  float4x4* transformPtr;
  WorldData* worldDataPtr;
  Light* lightPtr;
}

struct PushConstants {
  Addresses* buffers;
  uint transformIndex;
  uint vertexOffset;
  uint texIndex;
  uint numLights;
};

enum LightType : int32_t { POINTLIGHT, SPOTLIGHT, DIRLIGHT };

struct Light {
  float3 pos;
  float param1;
  float3 dir;
  float param2;
  float3 color;
  float param3;
  LightType type;
};
