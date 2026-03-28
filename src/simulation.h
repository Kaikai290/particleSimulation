#ifndef SIMULATION_H
#define SIMULATION_H

#include <memory>
#include <vector>

#include "camera.h"
#include "event.h"
#include "layer.h"
#include "renderer/vao.h"

#include "particle.h"


class Simulation : public LZ::Layer {
public:
  Simulation();
  ~Simulation();

  void planeSetup();
  virtual void event(LZ::Event& event);
  virtual void update(float deltaTime);
  virtual void render();

  void processKey(LZ::KeyEvent& keyEvent);
  void processMouseMove(LZ::MouseMoveEvent& mouseEvent);

private:
  std::shared_ptr<LZ::LazyCamera> mainCamera;
  ShaderManager shader;
  ShaderManager planeShader;
  GLuint planeVAO, planeVBO;
  VAO temp;

  float m_deltaTime = 0;
  int m_lastX = 0;
  int m_lastY = 0;
  int xOffset = 0;
  int yOffset = 0;

  
  std::vector<Particle> particleList;

};

#endif
