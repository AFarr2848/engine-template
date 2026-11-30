#include "structs.slang"

struct VertexOutput {
  float4 position : SV_Position;
  float3 normal;
  float2 uv : TEXCOORD0;
};

[vk::push_constant]
ConstantBuffer<PushConstants> pc;

[shader("vertex")]
VertexOutput vertexMain(uint vertexID: SV_VertexID) {
  VertexOutput output;
  Addresses buffers = *pc.buffers;
  WorldData worldData = *buffers.worldDataPtr;
  float4x4 transform = buffers.transformPtr[pc.transformIndex];

  Vertex* vertexPtr = buffers.vertexPtr;

  Vertex v = vertexPtr[vertexID + pc.vertexOffset];

  output.position =
      mul(worldData.proj, mul(worldData.view, mul(transform, float4(v.position, 1.0))));
  output.normal = v.normal;
  output.uv = v.uv;

  return output;
}

[vk::binding(0, 0)]
Sampler2D globalTextures[];

[shader("fragment")]
float4 fragmentMain(VertexOutput input) : SV_Target {
  input.normal *= 0.5;
  input.normal += 0.5;
  return float4(input.normal, 1.0);
}
