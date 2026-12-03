#pragma once

#include <vector>
#include <memory>

#include "./material.hpp"

namespace engine {
class MaterialRegistry {
public:

    MaterialRegistry(size_t maxMaterialCount);
    ~MaterialRegistry();

    MaterialRegistry(const MaterialRegistry &) = delete;
    MaterialRegistry &operator=(const MaterialRegistry &) = delete;

    uint32_t addMaterial(Material material);

    //std::vector<vk::DescriptorImageInfo> getDescriptors();
private:
    size_t _maxMaterialCount;
    std::vector<Material> _materials; 
};
}