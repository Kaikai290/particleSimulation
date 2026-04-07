#version 460 core

out vec4 fragColour;

in vec3 o_pos;
in vec3 o_normal;

layout(std140, binding = 1) uniform data {
  vec3 origin;
};


vec3 lightPosition = vec3(10.0f, 10.0f, -100.0f);

void main()
{
  vec3 norm = normalize(o_normal);
  vec3 lightDirection = normalize(o_pos);
  float diff = max(dot(norm, lightDirection), 0.6);
	fragColour = vec4((vec3(0.95, 0.25f, 0.55f) * diff), 0.7);
}
