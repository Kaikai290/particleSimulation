#ifndef SIM_GUI_H
#define SIM_GUI_H

#include "overlay.h"

#include "../simulation.h"

class SimGUI: public LZ::Overlay {
public:
  SimGUI();
  ~SimGUI() {}

  virtual void update(float deltaTime) {}

  virtual void render();
  
  void checklist();
  void editParticleCount();
private:
  SimulationData* m_data;
  AppData* m_appData;
};

#endif


