#ifndef SIMULATION_H
#define SIMULATION_H

#include <memory>
#include <vector>

#include "camera.h"
#include "event.h"
#include "layer.h"
#include "renderer/vao.h"

#include "particle.h"
#include "container.h"

struct SimulationData {
  unsigned int particleCount = 30;
  std::vector<ParticleData> particleData[2] = {};
  float radius = 0.1;
};

struct AppData {
  bool cursorLock = true;
  bool paused = false;
  bool countEdited = false;
  bool radiusEdited = false;

  std::shared_ptr<LZ::LazyCamera> camera;
};

class Simulation : public LZ::Layer {
public:
  Simulation();
  ~Simulation();

  void reset();

  void shutdown();
  void shutdown_opengl();

  void planeSetup();
  void renderPlane();

  void particleSetup();
  void placeParticles();
  void loadParticle();
  void deletaParticleData();
  void resetParticle();
  void resetParticlDataBuffer();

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

  SimulationData m_data;
  AppData m_appData;
private:
  std::shared_ptr<LZ::LazyCamera> mainCamera;
  std::shared_ptr<Particle> particle;
  ShaderManager shader;
  ShaderManager planeShader;
  GLuint pvBuffer, containerDataBuffer;

  std::shared_ptr<Container> container;


  float m_deltaTime = 0;
  int m_lastX = 0;
  int m_lastY = 0;
  int xOffset = 0;
  int yOffset = 0;
  int iter = 0;

  

};

#endif
