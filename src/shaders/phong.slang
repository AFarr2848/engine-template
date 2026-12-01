#include "structs.slang"

struct VertexOutput {
  float4 position : SV_Position;
  float3 worldPos;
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
  output.worldPos = mul(transform, float4(v.position, 1.0)).xyz;
  output.normal = v.normal;
  output.uv = v.uv;

  return output;
}

[vk::binding(0, 0)]
Sampler2D globalTextures[];

[shader("fragment")]
float4 fragmentMain(VertexOutput input) : SV_Target {
  float3 phong = 0;

  for (int i = 0; i < pc.numLights; i++) {
    Light light = pc.buffers->lightPtr[i];
    if (light.type == LightType::POINTLIGHT) {
      phong += calculatePointLight(input, light);
    } else if (light.type == LightType::SPOTLIGHT) {
      phong += calculateSpotLight(input, light);
    } else if (light.type == LightType::DIRLIGHT) {
      phong += calculateDirLight(input, light);
    }
  }

  return float4(globalTextures[pc.texIndex].Sample(input.uv).xyz * phong, 1.0);
}

float3 calculatePointLight(VertexOutput inVert, Light light) {
  WorldData worldData = *pc.buffers->worldDataPtr;

  float dist = distance(inVert.worldPos, light.pos);
  float attenuation = 1.0 / (worldData.attConstant + worldData.attLinear * dist +
                             worldData.attQuadratic * (dist * dist));

  float3 lightDir = normalize(light.pos - inVert.worldPos);
  float3 norm = normalize(inVert.normal);

  float3 ambientLight = worldData.ambientStrength * light.color;

  float diff = max(dot(norm, lightDir), 0.0);
  float3 diffLight = diff * light.color * worldData.diffuseStrength;

  float3 viewDir = normalize(worldData.cameraPos - inVert.worldPos);
  float3 reflectDir = reflect(-lightDir, norm);
  float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
  float3 specLight = worldData.specularStrength * spec * light.color;

  ambientLight *= attenuation;
  diffLight *= attenuation;
  specLight *= attenuation;

  return (ambientLight + diffLight + specLight);
}

float3 calculateDirLight(VertexOutput inVert, Light light) {
  WorldData worldData = *pc.buffers->worldDataPtr;

  float3 lightDir = normalize(light.dir);
  float3 norm = normalize(inVert.normal);

  float3 ambientLight = worldData.ambientStrength * light.color;

  float diff = max(dot(norm, lightDir), 0.0);
  float3 diffLight = diff * light.color * worldData.diffuseStrength;

  float3 viewDir = normalize(worldData.cameraPos - inVert.worldPos);
  float3 reflectDir = reflect(-lightDir, norm);
  float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
  float3 specLight = worldData.specularStrength * spec * light.color;

  return (ambientLight + diffLight + specLight);
}

float3 calculateSpotLight(VertexOutput inVert, Light light) {
  WorldData worldData = *pc.buffers->worldDataPtr;

  float3 norm = normalize(inVert.normal);

  float3 lightDir = normalize(light.pos - inVert.worldPos);
  float3 viewDir = normalize(worldData.cameraPos - inVert.worldPos);
  // diffuse shading

  float diff = max(dot(norm, lightDir), 0.0);
  // specular shading
  float3 reflectDir = reflect(-lightDir, norm);
  float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);

  // attenuation
  float dist = length(light.pos - inVert.worldPos);
  float attenuation = 1.0 / (worldData.attConstant + worldData.attLinear * dist +
                             worldData.attQuadratic * (dist * dist));
  // spotlight intensity
  float theta = dot(lightDir, normalize(-light.dir));
  float epsilon = light.param1 - light.param2;
  float intensity = clamp((theta - light.param2) / epsilon, 0.0, 1.0);
  // combine results
  float3 ambient = light.color;
  float3 diffuse = light.color * diff;
  float3 specular = light.color * spec;
  ambient *= attenuation * intensity;
  diffuse *= attenuation * intensity;
  specular *= attenuation * intensity;
  return (ambient + diffuse + specular);
}

