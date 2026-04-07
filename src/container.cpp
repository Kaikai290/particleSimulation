#include "container.h"

Container::Container() {
  origin = glm::vec3(0.0f);
  dimension = glm::vec3(20.0f);

  makeModel();
}

Container::~Container() {
  shutdown_opengl();
}
