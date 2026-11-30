
struct Vertex {
  float3 position;
  float pad0;
  float3 normal;
  float pad1;
  float2 uv;
  float2 pad2;
};

struct WorldData {
  float4x4 view;
  float4x4 model;
  float4x4 proj;
  float3 cameraPos;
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
};

enum LightType : int32_t { POINTLIGHT, SPOTLIGHT, DIRLIGHT };

struct Light {
  float3 pos;
  float3 dir;
  float3 color;
  LightType type;
  float param1;
  float param2;
};
