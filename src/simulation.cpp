#include "simulation.h"
#include "GLFW/glfw3.h"
#include "application.h"
#include "camera.h"
#include "event.h"
#include "window.h"
#include <memory>

static bool firstMove = true;
static float senstivity = 0.1;

Simulation::Simulation() {
 // planeSetup();
  particleList.push_back(Particle());

  particleList[0].makeSphere();
  particleList[0].loadSphere();

  LZ::ScreenDim screen = LZ::Application::getApplication().getDimensions();
  mainCamera = std::make_shared<LZ::LazyCamera>(screen.width, screen.height);
  glm::mat4 projection = glm::perspective(
      glm::radians(90.0f), mainCamera->getAspectRatio(), 0.1f, 10000.0f);
  mainCamera->setProjection(projection);
}

Simulation::~Simulation() {}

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
  m_deltaTime = deltaTime;
  mainCamera->turn(-(float)xOffset, (float)yOffset);
  mainCamera->update();
  xOffset = 0;
  yOffset = 0;
}

void Simulation::render() {
  glDisable(GL_CULL_FACE);
  glClearColor(0.3f, 0.62f, 0.89f, 1.0f);

  shader.useShader();

  glm::mat4 view = mainCamera->getView();
  shader.setMat4("view", view);

  glm::mat4 model = glm::mat4(1.0f);
  shader.setMat4("model", model);
  shader.setMat4("projection",
                 mainCamera->getProjection()); // needs to update if resized
  glBindVertexArray(particleList[0].particleVAO);
  glDrawArrays(GL_TRIANGLES, 0, particleList[0].getVerticesCount());
  planeShader.useShader();
  glBindVertexArray(planeVAO);
  glDrawArrays(GL_TRIANGLES, 0, 18);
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

void Simulation::planeSetup() {
  planeShader.createProgram();
  planeShader.setVertex("../res/shader/planeShader.vs");
  planeShader.setFragment("../res/shader/planeShader.fs");
  planeShader.createShader();
  glGenVertexArrays(1, &planeVAO);
  glBindVertexArray(planeVAO);

  glGenBuffers(1, &planeVBO);
  glBindBuffer(GL_ARRAY_BUFFER, planeVBO);

  glBufferData(GL_ARRAY_BUFFER, 18 * sizeof(float), NULL, GL_WRITE_ONLY);
  float *data = (float *)glMapBufferRange(GL_ARRAY_BUFFER, 0, 18*sizeof(float), GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_BUFFER_BIT);
  *data++ = -100.0f;
  *data++ = 0.0f;
  *data++ = -100.0f;

  *data = -100.0f;
  *data = 0.0f;
  *data = 100.0f;

  *data = 100.0f;
  *data = 0.0f;
  *data = -100.0f;

  /**data = -100.0f;
  data++;
  *data = 0.0f;
  data++;
  *data = 100.0f;
  data++;

  *data = 100.0f;
  data++;
  *data = 0.0f;
  data++;
  *data = -100.0f;
  data++;

  *data = 100.0f;
  data++;
  *data = 0.0f;
  data++;
  *data = 100.0f;
  data++;
  */

  glUnmapBuffer(GL_ARRAY_BUFFER);
}
