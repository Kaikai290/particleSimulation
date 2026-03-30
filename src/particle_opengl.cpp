#include "glm/ext/vector_float3.hpp"
#include "log.h"
#include "particle.h"
#include "window.h"

float v[] = {-0.5, 0.0, 0.0, 
            -0.5, 0.5, 0.0,
              0.5, 0.5, 0.0};

void Particle::loadSphere() {
  glGenVertexArrays(1, &particleVAO);

  glBindVertexArray(particleVAO);
  glGenBuffers(1, &particleVBO);
  glBindBuffer(GL_ARRAY_BUFFER, particleVBO);

  glBufferData(GL_ARRAY_BUFFER, sizeof(particleVertice) * vertices.size(), vertices.data(), GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3)*2, NULL);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3)*2, (void*)sizeof(glm::vec3));
  glEnableVertexAttribArray(1);
  
  glBindVertexArray(0);
}

void Particle::makeShader() {
  shader.createProgram();
  shader.setVertex("../res/shader/particleShader.vs");
  shader.setFragment("../res/shader/particleShader.fs");
  shader.createShader();
}

void Particle::shutdown_opengl() {
  glDeleteVertexArrays(1, &particleVAO);
  glDeleteBuffers(1, &particleVBO);
  LZ::Log::printInfo("Particle Vertices Buffer Deleted");
}
