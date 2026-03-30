#ifndef SIMULATION_H
#define SIMULATION_H

#include <memory>
#include <vector>

#include "camera.h"
#include "event.h"
#include "layer.h"
#include "renderer/vao.h"

#include "particle.h"

#define PARTICLECOUNT 10

class Simulation : public LZ::Layer {
public:
  Simulation();
  ~Simulation();

  void shutdown();
  void shutdown_opengl();

  void planeSetup();
  void renderPlane();

  void particleSetup();
  void placeParticles();
  void loadParticle();
  void renderParticles();

  void setUniforms();
  void updateData();

  void genParticleData(unsigned int count);
  void particleSim();

  virtual void event(LZ::Event& event);
  virtual void update(float deltaTime);
  virtual void render();

  void processKey(LZ::KeyEvent& keyEvent);
  void processMouseMove(LZ::MouseMoveEvent& mouseEvent);

private:
  std::shared_ptr<LZ::LazyCamera> mainCamera;
  std::shared_ptr<Particle> particle;
  ShaderManager shader;
  ShaderManager planeShader;
  GLuint planeVAO, planeVBO;
  GLuint pvBuffer, particleBuffer;
  VAO temp;

  std::vector<ParticleData> particleData[2];

  float m_deltaTime = 0;
  int m_lastX = 0;
  int m_lastY = 0;
  int xOffset = 0;
  int yOffset = 0;

  

};

#endif
