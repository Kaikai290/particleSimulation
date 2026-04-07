cmake_minimum_required(VERSION 3.30)

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-Wall")

project(Particle_Simulator VERSION 0.1 LANGUAGES C CXX)

set (CMAKE_CXX_STANDARD 17)

include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/vendor/LZ/src)
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/vendor/LZ/vendor/glad/include)
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/vendor/LZ/vendor/imgui)
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/vendor/LZ/vendor/imgui/backends)

add_executable(ParticleSimulator
  src/main.cpp

  src/test.h
  src/simulation.cpp
  src/simulation_opengl.cpp
  src/simulation.h
  src/particle.cpp
  src/particle_opengl.cpp
  src/particle.h
  src/container.cpp
  src/container_opengl.cpp
  src/container.h

  src/gui/sim_gui.cpp
  src/gui/sim_gui.h
)

add_subdirectory("./vendor/LZ")

target_link_libraries(ParticleSimulator PUBLIC graphicloader)
