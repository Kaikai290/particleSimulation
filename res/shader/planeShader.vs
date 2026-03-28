#version 460 core
layout (location = 0) in vec3 vertices;

uniform mat4 view;
uniform mat4 projection;

void main() {
  gl_Position =  projection * view * vec4(vertices, 1.0);
}
