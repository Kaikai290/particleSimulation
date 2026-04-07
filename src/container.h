#ifndef CONTAINER_H
#define CONTAINER_H

#include "renderer/shader_manager.h"

#include "glm/ext/vector_float3.hpp"

class Container {
public:
  Container();
  ~Container();

  void shutdown_opengl();

  void render();

  void makeModel();

  inline void setDimensions(glm::vec3 newDimension) { dimension = newDimension; }
  inline void setOrigin(glm::vec3 newOrigin) { origin = newOrigin; }

  inline glm::vec3* getDimension() { return &dimension;}
  inline glm::vec3* getOrigin() { return &origin;}
  friend class Simulation;
private:
  glm::vec3 origin;
  glm::vec3 dimension;

  ShaderManager shader;
  GLuint VAO, VBO;
};

#endif
