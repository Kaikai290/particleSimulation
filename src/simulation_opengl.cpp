#include "application.h"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"
#include "glm/gtc/quaternion.hpp"
#include "simulation.h"
#include "window.h"
#include <windows.h>

void Simulation::loadParticle() {
  particle = std::make_shared<Particle>();
  particle->makeSphere();
  particle->makeShader();
  particle->setupParticleComputeShader(m_data.particleData[0], m_data.particleData[1], m_data.particleCount);
  particle->loadSphere(m_data.particleData[0]);
}

void Simulation::renderParticles() {

  ShaderManager particleShader = particle->getShader();
  particleShader.useShader();
  GLuint particleVAO = particle->getVAO(iter%2);
  glBindVertexArray(particleVAO);
  glDrawArraysInstanced(GL_TRIANGLES, 0, particle->getVerticesCount(), m_data.particleCount);
}

void Simulation::renderPlane() {
  container->render();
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
  glm::vec3& origin = container->origin;
  glm::vec3& dimension = container->dimension;
  struct containerData {
    glm::vec3 origin;
    unsigned int :32;
    glm::vec3 dimension;
    unsigned int :32;
  };
  containerData data;
  data.origin = origin;
  data.dimension = dimension;
  glGenBuffers(1, &containerDataBuffer);
  glBindBuffer(GL_UNIFORM_BUFFER, containerDataBuffer);
  glBufferData(GL_UNIFORM_BUFFER, sizeof(containerData), &data, GL_DYNAMIC_DRAW);
  glBindBufferBase(GL_UNIFORM_BUFFER, 1, containerDataBuffer);
}

void Simulation::updateData() {
  glm::mat4 view = mainCamera->getView();
  glm::mat4 projection = mainCamera->getProjection();
  glm::mat4 pv = projection * view;
  glBindBuffer(GL_UNIFORM_BUFFER, pvBuffer);
  glBufferData(GL_UNIFORM_BUFFER, sizeof(glm::mat4), &pv, GL_DYNAMIC_DRAW);

  glm::vec3& origin = container->origin;
  glm::vec3& dimension = container->dimension;
  struct containerData {
    glm::vec3 origin;
    unsigned int :32;
    glm::vec3 dimension;
    unsigned int :32;
  };
  containerData data;
  data.origin = origin;
  data.dimension = dimension;
  glBindBuffer(GL_UNIFORM_BUFFER, containerDataBuffer);
  glBufferData(GL_UNIFORM_BUFFER, sizeof(containerData), &data, GL_DYNAMIC_DRAW);
}

void Simulation::particleSim() {
  //particle->particleSim(m_data.particleData[iter % 2],
//                        m_data.particleData[(iter + 1) % 2], m_deltaTime);
  particle->particleComputeShader.useShader();
  particle->particleComputeShader.setFloat("timestep", m_deltaTime);
  particle->particleComputeShader.setInt("particlecount" , (int)m_data.particleData[0].size());


  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, particle->particleComputeBuffer[iter%2]);
  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, particle->particleComputeBuffer[(iter%2) + 1]);
  glDispatchCompute(256, 1, 1);
}

void Simulation::resetParticlDataBuffer() {
  particle->setComputeBuffer(m_data.particleData[0]);
  iter = 0;
}

void Simulation::planeSetup() {
  container = std::make_shared<Container>();
}

void Simulation::shutdown_opengl() {
  glDeleteBuffers(1, &pvBuffer);
  glDeleteBuffers(1, &containerDataBuffer);
}
