#version 460 core

layout (location = 0) in vec3 vertices;
layout (location = 1) in vec3 normal; 
layout (location = 2) in vec4 pos; 
layout (location = 3) in vec4 vel; 

out vec4 vertexColour;
out vec3 o_normal;
out vec3 o_pos;
out float o_colour;

struct Data {
  vec4 pos_radius;
  vec4 velocity_rotation;
};

layout(std140, binding = 0) uniform mv {
  mat4 pv;
};


void main() {
  mat4 model = mat4(1.0);
  model[3][0] = pos.x;
  model[3][1] = pos.y;
  model[3][2] = pos.z;
  gl_Position =  pv * model * (vec4((pos.w * vertices), 1.0));

  o_normal = mat3(transpose(inverse(model))) * normal;
  o_pos = vec3(model * vec4(vertices, 1.0));
  o_colour = (abs(vel.x) + abs(vel.y) + abs(vel.z))/9;
}
