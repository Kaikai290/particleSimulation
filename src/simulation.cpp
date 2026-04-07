#include "simulation.h"
#include "GLFW/glfw3.h"
#include "application.h"
#include "camera.h"
#include "event.h"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float4.hpp"
#include "glm/gtc/random.hpp"
#include "particle.h"
#include "renderer/shader_manager.h"
#include "window.h"
#include <memory>

static bool firstMove = true;
static float senstivity = 0.1;

Simulation::Simulation() {
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  planeSetup();
  genParticleData(m_data.particleCount);
  loadParticle();
  particle->setContainer(*container);

  LZ::ScreenDim screen = LZ::Application::getApplication().getDimensions();
  mainCamera = std::make_shared<LZ::LazyCamera>(screen.width, screen.height);
  glm::mat4 projection = glm::perspective(
      glm::radians(90.0f), mainCamera->getAspectRatio(), 0.1f, 10000.0f);
  mainCamera->setProjection(projection);
  mainCamera->move(0.0, 5.0, 5.0);
  m_appData.camera = mainCamera;

  setUniforms();
}

Simulation::~Simulation() {
  shutdown();
  shutdown_opengl();
}

void Simulation::reset() {
  deletaParticleData();
  genParticleData(m_data.particleCount);
  resetParticlDataBuffer();
}

void Simulation::shutdown() { particle.reset(); }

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
  LZ::Log::printInfo(1 / deltaTime);
  m_deltaTime = deltaTime;
  mainCamera->turn(-(float)xOffset, (float)yOffset);
  mainCamera->update();
  xOffset = 0;
  yOffset = 0;

  if (m_appData.countEdited) {
    reset();
    m_appData.countEdited = false;
  }
  if (m_appData.radiusEdited) {
    reset();
    m_appData.radiusEdited = false;
  }
  if (m_appData.paused)
    return;
  particleSim();
}

void Simulation::render() {
  glDisable(GL_CULL_FACE);
  glClearColor(0.3f, 0.62f, 0.89f, 1.0f);

  updateData();

  renderParticles();
  renderPlane();

  if (!m_appData.paused)
    iter++;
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
  case GLFW_KEY_T:
    if (keyEvent.getAction() != GLFW_RELEASE) {
      if (m_appData.cursorLock) {
        glfwSetInputMode(LZ::Application::getApplication().getWindow(),
                         GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        m_appData.cursorLock = false;
      } else {
        glfwSetInputMode(LZ::Application::getApplication().getWindow(),
                         GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        m_appData.cursorLock = true;
        firstMove = true;
      }
    }
  }
}
void Simulation::processMouseMove(LZ::MouseMoveEvent &mouseEvent) {
  if (!m_appData.cursorLock)
    return;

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
  for (unsigned int i = 0; i != count; i++) {
    glm::vec4 pos_radius =
        glm::vec4(glm::linearRand(container->origin.x,
                                  container->origin.x + container->dimension.x),
                  glm::linearRand(container->origin.y,
                                  container->origin.y + container->dimension.y),
                  glm::linearRand(container->origin.z,
                                  container->origin.z + container->dimension.z),
                  m_data.radius);
    glm::vec4 velocity_mass =
        glm::vec4(glm::linearRand(-3, 3), glm::linearRand(-3, 3),
                  glm::linearRand(-3, 3), 1.0);
    ParticleData data = {pos_radius, velocity_mass};
    m_data.particleData[0].push_back(data);
    m_data.particleData[1].push_back(data);
  }
}
void Simulation::deletaParticleData() {
  m_data.particleData[0].clear();
  m_data.particleData[1].clear();
}

/*

*/
