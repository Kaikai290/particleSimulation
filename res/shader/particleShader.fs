#version 460 core

out vec4 fragColour;

in vec3 o_normal;
in vec3 o_pos;
in float o_colour;

vec3 lightPosition = vec3(10.0f, 10.0f, -100.0f);

void main()
{
  vec3 stopped = vec3(0.14, 0.43, 1.0);
  vec3 maxSpeed = vec3(1.0, 0.15, 0.15);
  vec3 speed = smoothstep(stopped, maxSpeed,vec3(o_colour));
  vec3 norm = normalize(o_normal);
  vec3 lightDirection = normalize(lightPosition - o_pos);
  float diff = max(dot(norm, lightDirection), 0.4);
	fragColour = vec4(speed * diff, 1.0);
}
