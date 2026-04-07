#version 460 core

uniform float restitution = 1.0;

struct particleData {
  vec4 pos_radius;
  vec4 velocity_mass;
};

particleData particleCollision(particleData me, particleData other) {

  vec3 distanceVector = me.pos_radius.xyz - other.pos_radius.xyz;
  float distance = length(distanceVector);

  if (distance > (2 * me.pos_radius.w)){
    return me;
  }

  vec3 collisionNorm = distanceVector/distance;

  vec3 relativeVelocity = me.velocity_mass.xyz - other.velocity_mass.xyz;
  float relativeNormVelocity = dot(relativeVelocity, collisionNorm);

  if(relativeNormVelocity > 0) {
    return me;
  }

  float velocity1 = dot(me.velocity_mass.xyz, collisionNorm);
  float velocity2 = dot(other.velocity_mass.xyz, collisionNorm);

  float massTotal = me.velocity_mass.w + other.velocity_mass.w;
  float averageRest = restitution;
  float averageRestPlus1 = averageRest + 1;

  float nominator = ((me.velocity_mass.w - (averageRest * other.velocity_mass.w)) * velocity1) +
                    (averageRestPlus1 * other.velocity_mass.w * velocity2);

  float finalVelocity1 = nominator/massTotal;


  me.velocity_mass.xyz = me.velocity_mass.xyz + (finalVelocity1 - velocity1) * collisionNorm;

  
  return me;
}
