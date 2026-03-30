#include "application.h"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"
#include "glm/gtc/quaternion.hpp"
#include "simulation.h"
#include "window.h"

void Simulation::loadParticle() {
  particle = std::make_shared<Particle>();
  particle->makeSphere();
  particle->loadSphere();
  particle->makeShader();
}

void Simulation::renderParticles() {
  ShaderManager particleShader = particle->getShader();
  particleShader.useShader();
  GLuint particleVAO = particle->getVAO();
  glBindVertexArray(particleVAO);
  glDrawArraysInstanced(GL_TRIANGLES, 0, particle->getVerticesCount(), PARTICLECOUNT);
}

void Simulation::renderPlane() {
  planeShader.useShader();
  glBindVertexArray(planeVAO);
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

void Simulation::setUniforms() {
  glm::mat4 view = mainCamera->getView();
  glm::mat4 projection = mainCamera->getProjection();
  glm::mat4 pv = projection * view;
  glGenBuffers(1, &pvBuffer);
  glBindBuffer(GL_UNIFORM_BUFFER, pvBuffer);
  glBufferData(GL_UNIFORM_BUFFER, sizeof(glm::mat4), &pv, GL_DYNAMIC_DRAW);
  glBindBufferBase(GL_UNIFORM_BUFFER, 0, pvBuffer);
  //mvpIndex = glGetUniformBlockIndex(planeShader.ShaderProgram, "mvp");
  //glUniformBlockBinding(planeShader.ShaderProgram, mvpIndex, 1);
  glGenBuffers(1, &particleBuffer);
  glBindBuffer(GL_UNIFORM_BUFFER, particleBuffer);
  glBufferData(GL_UNIFORM_BUFFER, PARTICLECOUNT * sizeof(glm::vec4) * 2, particleData[0].data(), GL_DYNAMIC_DRAW);
  glBindBufferBase(GL_UNIFORM_BUFFER, 1, particleBuffer);
}

void Simulation::updateData() {
  glm::mat4 view = mainCamera->getView();
  glm::mat4 projection = mainCamera->getProjection();
  glm::mat4 pv = projection * view;
  glBindBuffer(GL_UNIFORM_BUFFER, pvBuffer);
  glBufferData(GL_UNIFORM_BUFFER, sizeof(glm::mat4), &pv, GL_DYNAMIC_DRAW);

  glBindBuffer(GL_UNIFORM_BUFFER, particleBuffer);
  glBufferData(GL_UNIFORM_BUFFER, PARTICLECOUNT * sizeof(glm::vec4) * 2, particleData[0].data(), GL_DYNAMIC_DRAW);
}

void Simulation::shutdown_opengl() {
  glDeleteVertexArrays(1, &planeVAO);
  glDeleteBuffers(1, &planeVBO);
  glDeleteBuffers(1, &pvBuffer);
  glDeleteBuffers(1, &particleBuffer);
}
