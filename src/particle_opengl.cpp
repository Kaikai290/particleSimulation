#include "application.h"
#include "glm/ext/vector_float3.hpp"
#include "log.h"
#include "particle.h"
#include "renderer/shader_manager.h"
#include "window.h"
#include <vector>

float v[] = {-0.5, 0.0, 0.0, -0.5, 0.5, 0.0, 0.5, 0.5, 0.0};

void Particle::loadSphere(std::vector<ParticleData>& buffer1) {
  glGenBuffers(1, &particleVBO);
  glBindBuffer(GL_ARRAY_BUFFER, particleVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(particleVertice) * vertices.size(),
               vertices.data(), GL_STATIC_DRAW);

  glGenVertexArrays(2, particleVAO);

  glBindVertexArray(particleVAO[0]);
  glBindBuffer(GL_ARRAY_BUFFER, particleVBO);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3) * 2, NULL);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3) * 2,
                        (void *)sizeof(glm::vec3));

  glBindBuffer(GL_ARRAY_BUFFER, particleComputeBuffer[0]);
  glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(ParticleData), NULL);
  glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(ParticleData),
                        (void *)(sizeof(glm::vec4)));
  glVertexAttribDivisor(2, 1);
  glVertexAttribDivisor(3, 1);
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);
  glEnableVertexAttribArray(3);

  glBindVertexArray(particleVAO[1]);
  glBindBuffer(GL_ARRAY_BUFFER, particleVBO);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3) * 2, NULL);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3) * 2,
                        (void *)sizeof(glm::vec3));

  glBindBuffer(GL_ARRAY_BUFFER, particleComputeBuffer[1]);
  glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(ParticleData), NULL);
  glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(ParticleData),
                        (void *)(sizeof(glm::vec4)));
  glVertexAttribDivisor(2, 1);
  glVertexAttribDivisor(3, 1);
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);
  glEnableVertexAttribArray(3);

  setComputeBuffer(buffer1);
  return;
  glBindBuffer(GL_ARRAY_BUFFER, particleComputeBuffer[0]);
}

void Particle::setComputeBuffer(std::vector<ParticleData>& buffer) {
  glBindBuffer(GL_SHADER_STORAGE_BUFFER, particleComputeBuffer[0]);
  glBufferData(GL_SHADER_STORAGE_BUFFER, buffer.size() * sizeof(ParticleData),
               NULL, GL_DYNAMIC_COPY);
  glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

  glBindBuffer(GL_SHADER_STORAGE_BUFFER, particleComputeBuffer[1]);
  glBufferData(GL_SHADER_STORAGE_BUFFER, buffer.size() * sizeof(ParticleData) * 8,
               NULL, GL_DYNAMIC_COPY);
  glBindBuffer(GL_ARRAY_BUFFER, particleComputeBuffer[0]);

  ParticleData* ptr = reinterpret_cast<ParticleData *>(glMapBufferRange(GL_ARRAY_BUFFER, 0, buffer.size() * sizeof(ParticleData), GL_MAP_WRITE_BIT));
  for(int i = 0; i != static_cast<int>(buffer.size()); i++) {
      ptr[i].pos_radius = buffer.at(i).pos_radius;
      ptr[i].velocity_mass = buffer.at(i).velocity_mass;
    }
  glUnmapBuffer(GL_ARRAY_BUFFER);
}

void Particle::makeShader() {
  shader.createProgram();
  shader.setVertex("../res/shader/particleShader.vs");
  shader.setFragment("../res/shader/particleShader.fs");
  shader.createShader();
}

void Particle::shutdown_opengl() {
  glDeleteVertexArrays(2, particleVAO);
  glDeleteBuffers(1, &particleVBO);
  LZ::Log::printInfo("Particle Vertices Buffer Deleted");
}
void Particle::setupParticleComputeShader(std::vector<ParticleData>& buffer1,
                                          std::vector<ParticleData>& buffer2,
                                          unsigned int count) {
  std::cout << glGetError() << std::endl;
  particleComputeShader.createProgram();
  particleComputeShader.setCompute("../res/shader/particleSimulation.cs");
  particleComputeShader.setCompute("../res/shader/particleCollision.cs");
  particleComputeShader.createShader();
  particleComputeShader.useShader();

  glGenBuffers(2, particleComputeBuffer);
  glBindBuffer(GL_SHADER_STORAGE_BUFFER, particleComputeBuffer[0]);
  glBufferData(GL_SHADER_STORAGE_BUFFER, count * sizeof(ParticleData),
               NULL, GL_DYNAMIC_COPY);
  glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

  glBindBuffer(GL_SHADER_STORAGE_BUFFER, particleComputeBuffer[1]);
  glBufferData(GL_SHADER_STORAGE_BUFFER, count * sizeof(ParticleData) * 8,
               NULL, GL_DYNAMIC_COPY);
}
