#ifndef PARTICLE_H
#define PARTICLE_H

#include <glad/glad.h>
#include <glfw/glfw3.h>

#include <vector>

#include "glm/ext/vector_float3.hpp"

#include "renderer/shader_manager.h"

#define GRAVITY 9.8

#define PI 3.14
#define STACK 100
#define SLICE 100
#define RADIUS 1

struct ParticleData {
  glm::vec4 pos_radius;
  glm::vec4 velocity_mass;
};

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
  inline int getVerticesCount() { return vertices.size(); }
  void calculateNorm(particleVertice &v1, particleVertice &v2,
                     particleVertice &v3);

  void makeShader();

  void shutdown();

  void particleSim(std::vector<ParticleData>& readBuffer, std::vector<ParticleData>& writeBuffer, float deltaTime);

  inline double getMass() { return mass; }
  inline glm::vec3 getPosition() { return position; }
  inline glm::vec3 getVelocity() { return velocity; }
  inline ShaderManager getShader() { return shader; }
  inline GLuint& getVAO() { return particleVAO; }

private:
  void shutdown_opengl();

  GLuint particleVAO;
  GLuint particleVBO;
  ShaderManager shader;
  std::vector<particleVertice> vertices;

  double mass;
  glm::vec3 position;
  glm::vec3 velocity;
};

#endif
