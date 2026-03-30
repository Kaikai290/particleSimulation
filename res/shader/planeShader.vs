#version 460 core
layout (location = 0) in vec3 vertices;

layout(std140, binding = 0) uniform mv {
  mat4 pv;
};

void main() {
  gl_Position =  pv * vec4(vertices, 1.0);
}
