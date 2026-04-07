#version 460 core

layout(local_size_x = 256) in;

float gravity = 9.8;
uniform float containerR = 0.9;
uniform int particlecount;
uniform float timestep;

layout(std140, binding = 1) uniform data {
  vec3 origin;
  vec3 dimension;
};

struct particleData {
  vec4 pos_radius;
  vec4 velocity_mass;
};

layout(std430, binding = 0) buffer members_in {
  particleData particle[];
} input_data;

layout(std430, binding = 1) buffer members_out {
  particleData particle[];
} output_data;

shared particleData shared_member[gl_WorkGroupSize.x];

particleData containerCheck(particleData me) {
  if((me.pos_radius.x - me.pos_radius.w) < origin.x) {
    me.pos_radius.x = (origin.x + me.pos_radius.w);
    me.velocity_mass.x = -me.velocity_mass.x * containerR; 
  }
  if((me.pos_radius.x + me.pos_radius.w) > (origin.x + dimension.x)) {
    me.pos_radius.x = (origin.x + dimension.x - me.pos_radius.w);
    me.velocity_mass.x = -me.velocity_mass.x * containerR; 
  }
  if((me.pos_radius.y - me.pos_radius.w) < origin.y) {
    me.pos_radius.y = (origin.y + me.pos_radius.w);
    me.velocity_mass.y = -me.velocity_mass.y * containerR; 
  }
  if((me.pos_radius.y + me.pos_radius.w) > (origin.y + dimension.y)) {
    me.pos_radius.y = (origin.y + dimension.y - me.pos_radius.w);
    me.velocity_mass.y = -me.velocity_mass.y * containerR; 
  }
  if((me.pos_radius.z - me.pos_radius.w) < origin.z) {
    me.pos_radius.z = (origin.z + me.pos_radius.w);
    me.velocity_mass.z = -me.velocity_mass.z * containerR; 
  }
  if((me.pos_radius.z + me.pos_radius.w) > (origin.z + dimension.z)) {
    me.pos_radius.z = (origin.z + dimension.z - me.pos_radius.w);
    me.velocity_mass.z = -me.velocity_mass.z * containerR; 
  }
  return me;
}


particleData particleCollision(particleData me, particleData other);

void main() {
  
  int global_id = int(gl_GlobalInvocationID.x);
  int local_id = int(gl_LocalInvocationID.x);
  particleData me = input_data.particle[global_id];

  me.pos_radius.x = me.pos_radius.x + (timestep * me.velocity_mass.x);
  me.pos_radius.y = me.pos_radius.y + (timestep * me.velocity_mass.y);
  me.pos_radius.z = me.pos_radius.z + (timestep * me.velocity_mass.z);

  for(int i = 0; i < gl_NumWorkGroups.x; i++){

    for(int j = 0; j < gl_WorkGroupSize.x; j++) {
      if(((i * gl_WorkGroupSize.x) + j) < particlecount){
      
        if(((i * gl_WorkGroupSize.x) + j) != global_id) {
         particleData other = input_data.particle[i * gl_WorkGroupSize.x + j];
         me = particleCollision(me, other);
        }
        }
      //barrier();
      }
    }
  

  me = containerCheck(me);
  //if(abs(me.velocity_mass.x) < 0.05) {
  //  me.velocity_mass.x = 0;
  //}
  //if(abs(me.velocity_mass.y) < 0.05) {
  //  me.velocity_mass.y = 0;
  //}
  //if(abs(me.velocity_mass.z) < 0.05) {
  //  me.velocity_mass.z = 0;
  //}
  
  me.velocity_mass.y = me.velocity_mass.y - (9.8 * timestep);
  output_data.particle[global_id] = me;
}

