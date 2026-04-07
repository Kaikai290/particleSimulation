#include "particle.h"
#include "glm/common.hpp"
#include "glm/ext/quaternion_geometric.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"
#include "log.h"
#include "renderer/shader_manager.h"
#include <vector>

Particle::Particle()
    : mass(1.0), position(glm::vec3(1.0)), velocity(glm::vec3(1.0)) {}

Particle::~Particle() {
  shutdown();
  shutdown_opengl();
}

void Particle::shutdown() {}

void Particle::makeSphere() {
  for (int i = 0; i != STACK; i++) {
    double theta1 = ((double)(i) / STACK) * PI;
    double theta2;
    if (i + 1 == STACK) {
      theta2 = PI;
    } else {
      theta2 = ((double)(i + 1) / STACK) * PI;
    }

    for (int j = 0; j != SLICE; j++) {
      double phi1 = ((double)(j) / SLICE) * 2 * PI;
      double phi2;
      if ((j + 1) == SLICE) {
        phi2 = 0;
      } else {
        phi2 = ((double)(j + 1) / SLICE) * 2 * PI;
      }

      particleVertice vertice1 = particleVertice{
          glm::vec3((float)(sin(theta1) * cos(phi1)),
                    (float)(sin(theta1) * sin(phi1)), (float)(cos(theta1))),
          glm::vec3(0.0)};
      particleVertice vertice2 = particleVertice{
          glm::vec3((float)(sin(theta1) * cos(phi2)),
                    (float)(sin(theta1) * sin(phi2)), (float)(cos(theta1))),
          glm::vec3(0.0)};
      particleVertice vertice3 = particleVertice{
          glm::vec3((float)(sin(theta2) * cos(phi2)),
                    (float)(sin(theta2) * sin(phi2)), (float)(cos(theta2))),
          glm::vec3(0.0)};
      particleVertice vertice4 = particleVertice{
          glm::vec3((float)(sin(theta2) * cos(phi1)),
                    (float)(sin(theta2) * sin(phi1)), (float)(cos(theta2))),
          glm::vec3(0.0)};
      if (i == 0) {
        calculateNorm(vertice1, vertice3, vertice4);
        vertices.push_back(vertice1);
        vertices.push_back(vertice3);
        vertices.push_back(vertice4);
      } else if (i + 1 == STACK) {
        calculateNorm(vertice3, vertice1, vertice2);
        vertices.push_back(vertice3);
        vertices.push_back(vertice1);
        vertices.push_back(vertice2);
      } else {
        calculateNorm(vertice1, vertice2, vertice4);
        vertices.push_back(vertice1);
        vertices.push_back(vertice2);
        vertices.push_back(vertice4);
        calculateNorm(vertice2, vertice3, vertice4);
        vertices.push_back(vertice2);
        vertices.push_back(vertice3);
        vertices.push_back(vertice4);
      }
    }
  }
}

void Particle::calculateNorm(particleVertice &v1, particleVertice &v2,
                             particleVertice &v3) {
  glm::vec3 edgeNorm1 = v2.vertices - v1.vertices;
  glm::vec3 edgeNorm2 = v3.vertices - v1.vertices;
  glm::vec3 faceNorm = glm::normalize(glm::cross(edgeNorm1, edgeNorm2));

  v1.normals = faceNorm;
  v2.normals = faceNorm;
  v3.normals = faceNorm;
}

void Particle::setContainer(Container &container) {
  containerOrigin = container.getOrigin();
  containerDimension = container.getDimension();
}

void Particle::particleSim(std::vector<ParticleData> &readBuffer,
                           std::vector<ParticleData> &writeBuffer,
                           float deltaTime) {
  return;
  particleComputeShader.useShader();
  particleComputeShader.setFloat("timestep", deltaTime);
  static int i = 0;

  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, particleComputeBuffer[i]);
  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1,
                   particleComputeBuffer[(i + 1) % 2]);

  glDispatchCompute(256, 1, 1);
  i++;
  return;
  for (int i = 0; i != readBuffer.size(); i++) {
    ParticleData newData;
    newData.pos_radius = readBuffer[i].pos_radius;
    newData.velocity_mass = readBuffer[i].velocity_mass;
    for (int j = 0; j != readBuffer.size(); j++) {
      if (j == i)
        continue;
      ParticleData otherData;
      otherData.pos_radius = readBuffer[j].pos_radius;
      otherData.velocity_mass = readBuffer[j].velocity_mass;
      particleCollision(newData, otherData);
    }
    newData.pos_radius.x += newData.velocity_mass.x * deltaTime;
    newData.pos_radius.y += newData.velocity_mass.y * deltaTime;
    newData.pos_radius.z += newData.velocity_mass.z * deltaTime;
    newData.pos_radius.w = newData.pos_radius.w;
    newData.velocity_mass.x = newData.velocity_mass.x;
    newData.velocity_mass.z = newData.velocity_mass.z;
    simGravity(newData.velocity_mass, deltaTime);
    containerCheck(newData.pos_radius, newData.velocity_mass);
    newData.velocity_mass.w = newData.velocity_mass.w;
    writeBuffer[i] = newData;
  }
}

void Particle::simGravity(glm::vec4 &velocity, float deltaTime) {
  velocity.y = velocity.y - (GRAVITY * deltaTime);
}

void Particle::containerCheck(glm::vec4 &position, glm::vec4 &velocity) {
  if ((position.x - position.w) < containerOrigin->x) {
    velocity.x *= -.9;
    position.x = containerOrigin->x + position.w;
  } else if ((position.x + position.w) >
             (containerOrigin->x + containerDimension->x)) {
    velocity.x *= -.9;
    position.x = containerOrigin->x + containerDimension->x - position.w;
  }
  if ((position.z - position.w) < containerOrigin->z) {
    velocity.z *= -.9;
    position.z = containerOrigin->z + position.w;
  } else if ((position.z + position.w) >
             (containerOrigin->z + containerDimension->x)) {
    velocity.z *= -.9;
    position.z = containerOrigin->z + containerDimension->z - position.w;
  }
  if ((position.y - position.w) < containerOrigin->y) {
    velocity.y *= -.9;
    position.y = containerOrigin->y + position.w;
  } else if ((position.y + position.w) >
             (containerOrigin->y + containerDimension->y)) {
    velocity.y *= -.9;
    position.y = containerOrigin->y + containerDimension->y - position.w;
  }
}

void Particle::particleCollision(ParticleData &particle,
                                 ParticleData &otherParticle) {
  glm::vec3 distanceVector =
      glm::vec3(otherParticle.pos_radius) - glm::vec3(particle.pos_radius);
  glm::vec3 velocityVector = glm::vec3(otherParticle.velocity_mass) -
                             glm::vec3(particle.velocity_mass);

  float distance = distanceVector.x * distanceVector.x +
                   distanceVector.y * distanceVector.y +
                   distanceVector.z * distanceVector.z;
  float velocityMag = velocityVector.x * velocityVector.x +
                      velocityVector.y * velocityVector.y +
                      velocityVector.z * velocityVector.z;

  float radius = particle.pos_radius.w;
  if (distance > ((radius * 2) * (radius * 2)))
    return;

  if (velocityVector.x * distanceVector.x +
          velocityVector.y * distanceVector.y +
          velocityVector.z * distanceVector.z >=
      0)
    return;

  float mass1 = particle.velocity_mass.w;
  float mass2 = otherParticle.velocity_mass.w;
  float mass21 = otherParticle.velocity_mass.w / particle.velocity_mass.w;
  glm::vec4 dv21 = otherParticle.velocity_mass - particle.velocity_mass;

  // glm::vec4 centerMass = (velocity_mass.w * velocity_mass + otherVel.w *
  // otherVel)/(velocity_mass.w * otherVel.w);

  particle.velocity_mass = otherParticle.velocity_mass;
  if (distance < ((radius * 1.75) * (radius * 1.75))) {
    particle.velocity_mass.x += glm::normalize(distanceVector).x;
    particle.velocity_mass.y += glm::normalize(distanceVector).y;
    particle.velocity_mass.z += glm::normalize(distanceVector).z;
  }
  // velocity_mass = ((mass1-mass2)/(mass1+mass2))*velocity_mass + otherVel;
  // velocity_mass.x = -velocity_mass.x;
  // velocity_mass.y = -velocity_mass.y;
  // velocity_mass.z = -velocity_mass.z;
  // velocity_mass.w = mass1;
}
/*
  glm::vec4 distanceVector = otherPos - pos_radius;
  glm::vec4 velocityVector = otherVel - velocity_mass;

  float distance = distanceVector.x * distanceVector.x +
                   distanceVector.y * distanceVector.y +
                   distanceVector.z * distanceVector.z;

  if(distance > ((pos_radius.w * 2) * (pos_radius.w * 2)))
    return;

  velocity_mass.x *= -1;
  velocity_mass.x *= -1;
  velocity_mass.x *= -1;
  return;

}
*/
