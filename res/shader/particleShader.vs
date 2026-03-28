#version 460 core
layout (location = 0) in vec3 vertices;
layout (location = 1) in vec3 normal; 

out vec4 vertexColour;
out vec3 o_normal;
out vec3 o_pos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
  o_normal = mat3(transpose(inverse(model))) * normal;
  o_pos = vec3(model * vec4(vertices, 1.0));
   gl_Position =  projection * view * model * vec4(vertices, 1.0);
   //gl_Position  = move * vec4(aPos, 1.0);
}
