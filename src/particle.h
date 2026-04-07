#ifndef PARTICLE_H
#define PARTICLE_H

#include <glad/glad.h>
#include <glfw/glfw3.h>

#include <vector>

#include "glm/ext/vector_float3.hpp"

#include "glm/ext/vector_float4.hpp"
#include "renderer/shader_manager.h"

#include "container.h"

#define GRAVITY 9.8

#define PI 3.14
#define STACK 30
#define SLICE 30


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

  void shutdown();

  void makeSphere();
  void loadSphere(std::vector<ParticleData>& buffer1);
  inline int getVerticesCount() { return vertices.size(); }
  void calculateNorm(particleVertice &v1, particleVertice &v2,
                     particleVertice &v3);

  void setupParticleComputeShader(std::vector<ParticleData>& buffer1, std::vector<ParticleData>& buffer2, unsigned int count);
  void setComputeBuffer(std::vector<ParticleData>& buffer);


  void setContainer(Container& container);

  void makeShader();


  void particleSim(std::vector<ParticleData>& readBuffer, std::vector<ParticleData>& writeBuffer, float deltaTime);
  void containerCheck(glm::vec4& position, glm::vec4& velocity);
  void particleCollision(ParticleData& particle, ParticleData& otherParticle);

  void simGravity(glm::vec4& velocity, float deltaTime);

  inline double getMass() { return mass; }
  inline glm::vec3 getPosition() { return position; }
  inline glm::vec3 getVelocity() { return velocity; }
  inline ShaderManager getShader() { return shader; }
  inline GLuint& getVAO(unsigned int index) { return particleVAO[index]; }

  ShaderManager particleComputeShader;
  GLuint particleComputeBuffer[2];
private:
  void shutdown_opengl();

  GLuint particleVAO[2];
  GLuint particleVBO;
  ShaderManager shader;
  std::vector<particleVertice> vertices;

  
  glm::vec3* containerOrigin;
  glm::vec3* containerDimension;

  double mass;
  glm::vec3 position;
  glm::vec3 velocity;
};

#endif
