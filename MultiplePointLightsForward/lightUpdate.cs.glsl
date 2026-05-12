#version 450


layout(local_size_x = 64, local_size_y = 1, local_size_z = 1) in;

struct Light
{
    vec3  position;
    float range;
    vec3  color;
    float intensity;
};

struct LightDynamics
{
    vec3  velocity;
    float radius;
};

layout(binding = 1, std430) buffer Lights
{
    Light lights[];
};

layout(binding = 2, std430) buffer LightDynamicsBuffer
{
    LightDynamics dynamics[];
};

layout(location = 0) uniform float u_dt;
layout(location = 1) uniform vec3  u_roomHalfExtent;

void main()
{
    uint idx = gl_GlobalInvocationID.x;
    if (idx >= lights.length()) return;

    vec3  pos = lights[idx].position;
    vec3  vel = dynamics[idx].velocity;
    float r   = dynamics[idx].radius;

    pos += vel * u_dt;


    vec3 limit = u_roomHalfExtent - vec3(r);
    if (pos.x < -limit.x || pos.x > limit.x) vel.x = -vel.x;
    if (pos.y < -limit.y || pos.y > limit.y) vel.y = -vel.y;
    if (pos.z < -limit.z || pos.z > limit.z) vel.z = -vel.z;

    lights[idx].position   = pos;
    dynamics[idx].velocity = vel;
}