#version 450


layout(location = 0) in vec3 a_Position;

layout(binding = 0) uniform Matrices
{
    mat4 u_ViewMatrix;
    mat4 u_ProjectionMatrix;
};

struct Light
{
    vec3 position;
    float range;
    vec3 color;
    float intensity;
};

layout(binding = 1, std430) readonly buffer Lights
{
    Light lights[];
};

out vec3 v_Color;

void main()
{
    Light L = lights[gl_InstanceID];

    vec3 worldPos = L.position + a_Position * L.range;

    v_Color = L.color;

    gl_Position = u_ProjectionMatrix * u_ViewMatrix * vec4(worldPos, 1.0);
}