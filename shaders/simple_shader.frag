#version 450

//#extension GL_ARB_separate_shader_objects : enable

// TODO: Validate
layout (location = 0) in vec3 fragColor;
layout (location = 1) in vec3 fragPosWorld;
layout (location = 2) in vec3 fragNormalWorld;
layout (location = 3) in vec3 fragTexCoord;

layout (location = 0) out vec4 outColor;

// TODO: Validate
//layout(binding = 1) uniform sampler texSampler;
//layout(set = 0, binding = 2) uniform texture2D textures[8];

layout(set = 0, binding = 1) uniform sampler samp;
layout(set = 0, binding = 2) uniform texture2D textures[128];

// TODO: Validate
struct PointLight {
  vec4 position; // ignore w
  vec4 color; // w is intensity
};

// TODO: Validate
layout(set = 0, binding = 0) uniform GlobalUbo {
  mat4 projection;
  mat4 view;
  mat4 invView;
  vec4 ambientLightColor; // w is intensity
  PointLight pointLights[10];
  int numLights;
} ubo;

// TODO: Validate
layout(push_constant) uniform Push {
  mat4 modelMatrix;
  mat4 normalMatrix;
  //int textureIndex;

  float metallicFactor;               // Metallic property multiplier
  float roughnessFactor;              // Surface roughness multiplier
  int baseColorTextureSet;            // Texture binding index for base color (-1 = none)
  int physicalDescriptorTextureSet;   // Texture binding for metallic/roughness
  int normalTextureSet;               // Texture binding for normal maps
  int occlusionTextureSet;            // Texture binding for ambient occlusion
  int emissiveTextureSet;             // Texture binding for emissive maps
  float alphaMask;                    // Alpha masking enable flag
  float alphaMaskCutoff;              // Alpha cutoff threshold
} push;

/*
layout(push_constant) uniform PerModel {
  int textureIndex;
} perModel;
*/

void main() {
  //vec3 diffuseLight = ubo.ambientLightColor.xyz * ubo.ambientLightColor.w;
  //vec3 specularLight = vec3(0.0);
  //vec3 surfaceNormal = normalize(fragNormalWorld);

  vec3 cameraPosWorld = ubo.invView[3].xyz;
  vec3 viewDirection = normalize(cameraPosWorld - fragPosWorld);

  /*
  for (int i = 0; i < ubo.numLights; i++) {
    PointLight light = ubo.pointLights[i];
    vec3 directionToLight = light.position.xyz - fragPosWorld;
    float attenuation = 1.0 / dot(directionToLight, directionToLight); // distance squared
    directionToLight = normalize(directionToLight);

    float cosAngIncidence = max(dot(surfaceNormal, directionToLight), 0);
    vec3 intensity = light.color.xyz * light.color.w * attenuation;

    diffuseLight += intensity * cosAngIncidence;

    // specular lighting
    vec3 halfAngle = normalize(directionToLight + viewDirection);
    float blinnTerm = dot(surfaceNormal, halfAngle);
    blinnTerm = clamp(blinnTerm, 0, 1);
    blinnTerm = pow(blinnTerm, 512.0); // higher values -> sharper highlight
    specularLight += intensity * blinnTerm;
  }
  */
  
  //outColor = vec4(diffuseLight * fragColor + specularLight * fragColor, 1.0);
  //outColor = vec4(fragTexCoord, 0.0, 1.0);

  vec2 texCoord2d = vec2(fragTexCoord.x, fragTexCoord.y);
  //outColor = texture(texSampler, texCoord2d);

  vec4 missingTextureColor = vec4(1.0f, 0.01f, 0.58f, 1.0f);
  //outColor = vec4(0.5f);
  if (push.baseColorTextureSet >= 0) {
    outColor = texture(sampler2D(textures[push.baseColorTextureSet], samp), texCoord2d);
  } else {
    outColor = missingTextureColor;
  }
	//outColor = texture(sampler2D(textures[perModel.textureIndex], texSampler), texCoord2d)
}
