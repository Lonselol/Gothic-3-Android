#version 450

// (Fix 1054) The shadow map of the world drawn instanced: as mesh_inst.vert, but into the light's space
// (Scene.shadowVP, the matrix the map is drawn with); shadow.frag reads only the uv and the cutoff.
layout(push_constant, std140) uniform Push {
  mat4 mvp;     // (not used here)
  mat4 model;   // model[0][3] = alpha cutoff, model[2][3] = uv scale, model[3][3] = mode (wind 3/4)
  } push;

layout(binding = 2, std140) uniform Scene {
  mat4 shadowVP;
  vec4 camera;
  vec4 sun;
  vec4 params;     // x: time (s)
  } scene;

struct InstData {
  mat4 model;
  vec4 extra;
  };
layout(binding = 5, std430) readonly buffer Inst {
  InstData inst[];
  };

layout(location = 0) in vec3 inPos;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inUV;
layout(location = 3) in float inAO;
layout(location = 4) in float inBlend;

layout(location = 1) out vec2  outUV;
layout(location = 2) out float outCutoff;

void main() {
  mat4  M    = inst[gl_InstanceIndex].model;
  vec3  p    = inPos;
  float mode = push.model[3][3];
  if(mode > 2.5 && mode < 4.5) {     // the wind, as in mesh.vert (the shadow moves with the plant)
    bool  tree = mode > 3.5;
    vec3  wp   = (M * vec4(inPos, 1.0)).xyz;
    float ph   = dot(wp.xz, vec2(0.0011, 0.0007));
    float t    = scene.params.x;
    float s    = sin(t * (tree ? 0.9 : 1.7) + ph) * 0.7 + sin(t * (tree ? 1.7 : 3.1) + ph * 2.3) * 0.3;
    float k    = tree ? 0.006 : 0.09;
    float hgt  = clamp(inPos.y, 0.0, tree ? 2500.0 : 250.0);
    p.xz += vec2(s, s * 0.55) * k * hgt;
    }
  vec4 world  = M * vec4(p, 1.0);
  gl_Position = scene.shadowVP * vec4(world.xyz, 1.0);
  outUV       = inUV * push.model[2][3];
  outCutoff   = push.model[0][3];
  }
