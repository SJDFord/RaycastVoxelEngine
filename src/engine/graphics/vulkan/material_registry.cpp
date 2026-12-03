#include "material_registry.hpp"

namespace engine {


MaterialRegistry::MaterialRegistry(size_t maxMaterialCount): _maxMaterialCount{maxMaterialCount} {

}

MaterialRegistry::~MaterialRegistry() {

}


uint32_t MaterialRegistry::addMaterial(Material material) {
    assert(_materials.size() < _maxMaterialCount && "Max material count exceeded");
    
    _materials.push_back(material);
    return _materials.size() - 1;
}

/*
std::vector<vk::DescriptorImageInfo> ImageRegistry::getDescriptors() {
  std::vector<vk::DescriptorImageInfo> imageInfoDescriptors;
  imageInfoDescriptors.resize(_maxImageCount);
  for (uint32_t i = 0; i < _images.size(); ++i) {
    imageInfoDescriptors[i].sampler = nullptr;
	  imageInfoDescriptors[i].imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
    imageInfoDescriptors[i].imageView = _images[i]->GetImageView();
  }
  return imageInfoDescriptors;
}
*/

}