#version 460 core
layout (location = 0) in vec3 vertices;
layout (location = 1) in vec3 normal;

layout(std140, binding = 0) uniform mv {
  mat4 pv;
};

out vec3 o_pos;
out vec3 o_normal;


void main() {
  o_normal = mat3(transpose(inverse(mat4(1.0)))) * normal;

  gl_Position =  pv * vec4(vertices, 1.0);
  o_pos = vertices;
}
