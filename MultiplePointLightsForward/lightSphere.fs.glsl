#version 450



in vec3 v_Color;
out vec4 o_FragColor;

void main()
{
    o_FragColor = vec4(v_Color * 0.8 + vec3(0.2), 1.0);
}