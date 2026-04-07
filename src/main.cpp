#include <iostream>

#include "application.h"

#include "simulation.h"
#include "gui/sim_gui.h"

int main() {
  LZ::ApplicationSpec spec;
  spec.mouseLock = true;
  spec.dimensions.setDimension(1200, 900);

  LZ::Application app(spec);

  app.pushLayer<Simulation>();
  app.pushOverlay<SimGUI>();

  app.run();
}
