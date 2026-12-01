#pragma once

#include <glm/glm.hpp>

namespace engine {

struct SimplePushConstantData {
  glm::mat4 modelMatrix{1.f};
  glm::mat4 normalMatrix{1.f};
  //int textureIndex;

  //float4 baseColorFactor;             // Base color tint/multiplier
  float metallicFactor;               // Metallic property multiplier
  float roughnessFactor;              // Surface roughness multiplier
  int baseColorTextureSet;            // Texture binding index for base color (-1 = none)
  int physicalDescriptorTextureSet;   // Texture binding for metallic/roughness
  int normalTextureSet;               // Texture binding for normal maps
  int occlusionTextureSet;            // Texture binding for ambient occlusion
  int emissiveTextureSet;             // Texture binding for emissive maps
  float alphaMask;                    // Alpha masking enable flag
  float alphaMaskCutoff;              // Alpha cutoff threshold
};

struct PerModelPushConstantData {
  int textureIndex;
};

}