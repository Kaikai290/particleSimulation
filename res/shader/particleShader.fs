#version 460 core

out vec4 fragColour;

in vec3 o_normal;
in vec3 o_pos;

vec3 lightPosition = vec3(10.0f, 10.0f, -100.0f);

void main()
{
  vec3 norm = normalize(o_normal);
  vec3 lightDirection = normalize(lightPosition - o_pos);
  float diff = max(dot(norm, lightDirection), 0.1);
	fragColour = vec4(1.0f, 0.0f, 0.4f, 1.0f) * diff;
}
