#pragma once

#include "buffer.hpp"
#include "../vertex.hpp"
#include "../mesh.hpp"
#include <glm/gtx/string_cast.hpp>
#include "one_time_command_submitter.hpp"

// libs
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

// std
#include <memory>
#include <vector>
#include <iostream>
#include <utility>

namespace engine {
struct ModelMesh {
  Mesh mesh;
  glm::mat4 meshMatrix;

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

class Model {
 public:
  Model(
    vk::Device device, 
    vk::PhysicalDevice physicalDevice, 
    engine::OneTimeCommandSubmitter& commandSubmitter,
    const std::vector<ModelMesh>& meshes
  );
  ~Model();

  Model(const Model &) = delete;
  Model &operator=(const Model &) = delete;

  /*
  static std::unique_ptr<Model> createModelFromFile(
      vk::Device device, const std::string &filepath);
*/

  void bind(vk::CommandBuffer commandBuffer, const vk::PipelineLayout& pipelineLayout);
  void draw(vk::CommandBuffer commandBuffer, const vk::PipelineLayout& pipelineLayout, glm::mat4 modelMatrix);
  void setName(std::string name);

 private:
  std::unique_ptr<engine::Buffer> createVertexBuffer(engine::OneTimeCommandSubmitter& commandSubmitter, const std::vector<Vertex> &vertices);
  std::unique_ptr<engine::Buffer> createIndexBuffer(engine::OneTimeCommandSubmitter& commandSubmitter, const std::vector<uint32_t> &indices);

  std::string _name;
  vk::Device _device;
  vk::PhysicalDevice _physicalDevice;

  std::vector<std::unique_ptr<engine::Buffer>> _vertexBuffers;
  std::vector<std::unique_ptr<engine::Buffer>> _indexBuffers;

  struct Material {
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

  struct ModelComponent {
    uint32_t vertexCount;
    uint32_t indexCount;
    int vertexBufferIndex;
    int indexBufferIndex;
    glm::mat4 meshMatrix;
    Material material;
  };

  std::vector<ModelComponent> _components;

  /*
  std::unique_ptr<engine::Buffer> vertexBuffer;
  uint32_t vertexCount;

  bool hasIndexBuffer = false;
  std::unique_ptr<engine::Buffer> indexBuffer;
  uint32_t indexCount;
  */
};
}  // namespace lve
