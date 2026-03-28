#ifndef PARTICLE_H
#define PARTICLE_H

#include <glad/glad.h>
#include <glfw/glfw3.h>

#include <vector>

#include "glm/ext/vector_float3.hpp"

#include "renderer/shader_manager.h"

struct particleVertice {
  glm::vec3 vertices;
  glm::vec3 normals;
};

class Particle {
public:
  Particle();
  ~Particle();

  void makeSphere(); 
  void loadSphere(); 
  inline int getVerticesCount() { return verticesCount; }
  void calculateNorm(particleVertice& v1, particleVertice& v2, particleVertice& v3);

  void makeShader();

  void shutdown();

  inline double getMass() { return mass; }
  inline glm::vec3 getPosition() { return position; }
  inline glm::vec3 getVelocity() { return velocity; }
public:
   GLuint particleVAO;
   GLuint particleVBO;
   ShaderManager shader;

private:
  std::vector<particleVertice> vertices;
  int verticesCount;

  double mass;
  glm::vec3 position;
  glm::vec3 velocity;
};

#endif
