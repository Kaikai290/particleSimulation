#include "particle.h"
#include "glm/ext/quaternion_geometric.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/common.hpp"
#include "log.h"
#include "renderer/shader_manager.h"

#define PI 3.14
#define STACK 1000
#define SLICE 1000
#define RADIUS 1
 
//GLuint Particle::particleVAO;
//GLuint Particle::particleVBO;
//int Particle::verticesCount = 0;
//ShaderManager Particle::shader = ShaderManager();


Particle::Particle() : mass(1.0), position(glm::vec3(1.0)), velocity(glm::vec3(1.0)){
  makeShader();
}

Particle::~Particle() {shutdown();}

void Particle::shutdown() {}


void Particle::makeSphere() {
  for(int i = 0; i != STACK; i++) {
    double theta1 = ((double)(i)/STACK)*PI;
    double theta2;
    if(i+1 == STACK) {
      theta2 = PI;
    } else {
      theta2 = ((double)(i + 1)/STACK)*PI;
    }

    for(int j = 0; j != SLICE; j++) {
      double phi1 = ((double)(j)/SLICE)*2*PI;
      double phi2;
      if((j+1) == SLICE){
        phi2 = 0;
      }
      else {
        phi2 = ((double)(j + 1)/SLICE)*2*PI;
      }

      particleVertice vertice1 = particleVertice{
                                      glm::vec3((float)(RADIUS * sin(theta1) * cos(phi1)),
                                     (float)(RADIUS * sin(theta1) * sin(phi1)),
                                     (float)(RADIUS * cos(theta1))),
                                      glm::vec3(0.0)};
      particleVertice vertice2 = particleVertice{
                                      glm::vec3((float)(RADIUS * sin(theta1) * cos(phi2)),
                                     (float)(RADIUS * sin(theta1) * sin(phi2)),
                                     (float)(RADIUS * cos(theta1))),
                                      glm::vec3(0.0)};
      particleVertice vertice3 = particleVertice{
                                      glm::vec3((float)(RADIUS * sin(theta2) * cos(phi2)),
                                     (float)(RADIUS * sin(theta2) * sin(phi2)),
                                     (float)(RADIUS * cos(theta2))),
                                      glm::vec3(0.0)};
      particleVertice vertice4 = particleVertice{
                                      glm::vec3((float)(RADIUS * sin(theta2) * cos(phi1)),
                                     (float)(RADIUS * sin(theta2) * sin(phi1)),
                                     (float)(RADIUS * cos(theta2))),
                                      glm::vec3(0.0)};
      if(i == 0) {
        calculateNorm(vertice1, vertice3, vertice4);
        vertices.push_back(vertice1);
        vertices.push_back(vertice3);
        vertices.push_back(vertice4);
        verticesCount += 9;
      } else if (i+1 == STACK) {
        calculateNorm(vertice3, vertice1, vertice2);
        vertices.push_back(vertice3);
        vertices.push_back(vertice1);
        vertices.push_back(vertice2);
        verticesCount += 9;
      } else {
        calculateNorm(vertice1, vertice2, vertice4);
        vertices.push_back(vertice1);
        vertices.push_back(vertice2);
        vertices.push_back(vertice4);
        calculateNorm(vertice2, vertice3, vertice4);
        vertices.push_back(vertice2);
        vertices.push_back(vertice3);
        vertices.push_back(vertice4);
        verticesCount += 18;
      }
    }
  }
}

void Particle::calculateNorm(particleVertice& v1, particleVertice& v2, particleVertice& v3) {
  glm::vec3 edgeNorm1 = v2.vertices - v1.vertices;
  glm::vec3 edgeNorm2 = v3.vertices - v1.vertices;
  glm::vec3 faceNorm = glm::normalize(glm::cross(edgeNorm1, edgeNorm2));

  v1.normals = faceNorm;
  v2.normals = faceNorm;
  v3.normals = faceNorm;
}
