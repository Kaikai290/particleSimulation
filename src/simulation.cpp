#include "simulation.h"
#include "GLFW/glfw3.h"
#include "application.h"
#include "camera.h"
#include "event.h"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float4.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "renderer/shader_manager.h"
#include "window.h"
#include <memory>

static bool firstMove = true;
static float senstivity = 0.1;

Simulation::Simulation() {
  planeSetup();
  loadParticle();
  genParticleData(PARTICLECOUNT);

  LZ::ScreenDim screen = LZ::Application::getApplication().getDimensions();
  mainCamera = std::make_shared<LZ::LazyCamera>(screen.width, screen.height);
  glm::mat4 projection = glm::perspective(
      glm::radians(90.0f), mainCamera->getAspectRatio(), 0.1f, 10000.0f);
  mainCamera->setProjection(projection);
  mainCamera->move(0.0, 5.0, 5.0);

  setUniforms();
}

Simulation::~Simulation() {
  shutdown();
  shutdown_opengl();
}

void Simulation::shutdown() {
  particle.reset();
}

void Simulation::event(LZ::Event &event) {
  switch (event.getEventType()) {
  case LZ::MouseMove: {
    LZ::MouseMoveEvent *mouseMove = static_cast<LZ::MouseMoveEvent *>(&event);
    processMouseMove(*mouseMove);
    break;
  }
  case LZ::Key: {
    LZ::KeyEvent *key = static_cast<LZ::KeyEvent *>(&event);
    processKey(*key);
    break;
  }
  }
}

void Simulation::update(float deltaTime) {
  LZ::Log::printInfo(1/deltaTime);
  m_deltaTime = deltaTime;
  mainCamera->turn(-(float)xOffset, (float)yOffset);
  mainCamera->update();
  xOffset = 0;
  yOffset = 0;

  particleSim();
}

void Simulation::render() {
  glDisable(GL_CULL_FACE);
  glClearColor(0.3f, 0.62f, 0.89f, 1.0f);

  updateData();

  renderPlane();

  renderParticles();

}

void Simulation::processKey(LZ::KeyEvent &keyEvent) {
  float moveSpeed = 50;
  switch (keyEvent.getKeyCode()) {
  case GLFW_KEY_ESCAPE:
    LZ::Application::getApplication().stop();
    break;
  case GLFW_KEY_W:
    if (keyEvent.getAction() != GLFW_RELEASE)
      mainCamera->moveForward(m_deltaTime * moveSpeed);
    mainCamera->update();
    break;
  case GLFW_KEY_S:
    if (keyEvent.getAction() != GLFW_RELEASE)
      mainCamera->moveForward(m_deltaTime * (-moveSpeed));
    mainCamera->update();
    break;
  case GLFW_KEY_D:
    if (keyEvent.getAction() != GLFW_RELEASE)
      mainCamera->moveRight(m_deltaTime * moveSpeed);
    mainCamera->update();
    break;
  case GLFW_KEY_A:
    if (keyEvent.getAction() != GLFW_RELEASE)
      mainCamera->moveRight(m_deltaTime * (-moveSpeed));
    mainCamera->update();
    break;
  }
}
void Simulation::processMouseMove(LZ::MouseMoveEvent &mouseEvent) {
  if (firstMove == true) {
    m_lastX = mouseEvent.getXpos();
    m_lastY = mouseEvent.getYpos();
    firstMove = false;
  }
  xOffset += (m_lastX - mouseEvent.getXpos());
  yOffset += m_lastY - mouseEvent.getYpos();
  m_lastX = mouseEvent.getXpos();
  m_lastY = mouseEvent.getYpos();
}

void Simulation::genParticleData(unsigned int count) {
  for(unsigned int i = 0; i != count; i++) {
    glm::vec4 mass_pos = glm::vec4(3 * i, 10 + i, 0.0f, 1.0);
    glm::vec4 velocity_rotation = glm::vec4((15.0/i+1), 0.0, (60.0/i + 1), 0.0);
    ParticleData data = {mass_pos, velocity_rotation};
    particleData[0].push_back(data);
    particleData[1].push_back(data);
  }
  for(auto i: particleData[0]) {
    std::cout << i.pos_radius.x << std::endl;
  }
}

void Simulation::particleSim() {
  static int iter = 0;
  particle->particleSim(particleData[iter%2], particleData[(iter + 1)%2], m_deltaTime);
  iter++;
}

void Simulation::planeSetup() {
  planeShader.createProgram();
  planeShader.setVertex("../res/shader/planeShader.vs");
  planeShader.setFragment("../res/shader/planeShader.fs");
  planeShader.createShader();

  glGenVertexArrays(1, &planeVAO);
  glBindVertexArray(planeVAO);

  glGenBuffers(1, &planeVBO);
  glBindBuffer(GL_ARRAY_BUFFER, planeVBO);

  glBufferData(GL_ARRAY_BUFFER, 12 * sizeof(float), NULL, GL_STATIC_DRAW);
  float *data = (float *)glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
  ;
  *data++ = -100.0f;
  *data++ = 0.0f;
  *data++ = -100.0f;

  *data++ = -100.0f;
  *data++ = 0.0f;
  *data++ = 100.0f;

  *data++ = 100.0f;
  *data++ = 0.0f;
  *data++ = -100.0f;

  *data++ = 100.0f;
  *data++ = 0.0f;
  *data++ = 100.0f;

  glUnmapBuffer(GL_ARRAY_BUFFER);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);
  glEnableVertexAttribArray(0);
}
