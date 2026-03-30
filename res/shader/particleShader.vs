#version 460 core
layout (location = 0) in vec3 vertices;
layout (location = 1) in vec3 normal; 

out vec4 vertexColour;
out vec3 o_normal;
out vec3 o_pos;

struct Data {
  vec4 pos_radius;
  vec4 velocity_rotation;
};

layout(std140, binding = 0) uniform mv {
  mat4 pv;
};

layout(std140, binding = 1) uniform particleData {
  Data data[10];
};


void main() {
  int count = gl_InstanceID;
  mat4 model = mat4(1.0);
  model[3][0] = data[count].pos_radius.x;
  model[3][1] = data[count].pos_radius.y;
  model[3][2] = data[count].pos_radius.z;
  gl_Position =  pv * model * vec4(vertices, 1.0);

  o_normal = mat3(transpose(inverse(model))) * normal;
  o_pos = vec3(model * vec4(vertices, 1.0));
}
