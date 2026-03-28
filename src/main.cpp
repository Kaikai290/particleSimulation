#include <iostream>

#include "application.h"

#include "simulation.h"

int main() {
  LZ::ApplicationSpec spec;
  spec.mouseLock = true;

  LZ::Application app(spec);

  app.pushLayer<Simulation>();

  app.run();
}
