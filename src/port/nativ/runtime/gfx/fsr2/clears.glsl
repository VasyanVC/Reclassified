#version 450
// A virgin history and a camera cut must not inherit an uninitialized z buffer.
layout (local_size_x=64) in;
layout (set=1, binding=0, std430) buffer Depth { uint value[]; } z;
layout (set=1, binding=1, std430) buffer Counter { uint value; } spd;
layout (set=2, binding=0, std140) uniform Clear { uint count; uint farZ; } clear;
void main() {
    uint i = gl_GlobalInvocationID.x + gl_GlobalInvocationID.y * (64 * gl_NumWorkGroups.x);
    if (i == 0) spd.value = 0u;
    if (i < clear.count) z.value[i] = clear.farZ;
}
