#include "sim_gui.h"

#include "../simulation.h"
#include "application.h"

#include "glm/ext/vector_float3.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

SimGUI::SimGUI() {
  m_data = &LZ::Application::getApplication().getLayer<Simulation>()->m_data;
  m_appData = &LZ::Application::getApplication().getLayer<Simulation>()->m_appData;
}

void SimGUI::render() {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();
  bool p_open = true;
  ImGuiWindowFlags window_flags = 0;
  if (!ImGui::Begin("Particle Simulator", &p_open, window_flags)) {
    // Early out if the window is collapsed, as an optimization.
    ImGui::End();
    return;
  }
  float temp = 1;

  ImGui::BeginTable("Postion", 3);

  ImGui::TableNextRow();
  ImGui::TableSetColumnIndex(0);
  glm::vec3 camPos = m_appData->camera->getPosistion();
  ImGui::DragFloat3("idk" , &camPos.x, camPos.y, camPos.z);
  
  ImGui::EndTable();
 // ImGui::ShowDemoWindow();
  checklist();
  editParticleCount(); 
  ImGui::End();
  ImGui::Render();
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void SimGUI::checklist() {
  ImGui::Checkbox("Paused", &m_appData->paused);
}

void SimGUI::editParticleCount() {
  
  m_appData->countEdited |= ImGui::SliderInt("Particle Count" , (int *)&m_data->particleCount, 1, 10000);
  m_appData->radiusEdited |= ImGui::SliderFloat("Particle Size" , &m_data->radius, 0.1, 1);

}
