#version 450

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec3 a_Normal;
layout(location = 2) in vec2 a_TexCoords;

layout(binding = 0) uniform Matrices
{
	mat4 u_ViewMatrix;
	mat4 u_ProjectionMatrix;
};

layout(location = 0) uniform mat4 u_WorldMatrix;

out vec3 v_Position;
out vec3 v_Normal;
out vec2 v_TexCoords;

void main(void)
{
	v_TexCoords = vec2(a_TexCoords.x, 1.0 - a_TexCoords.y);

	v_Position = vec3(u_WorldMatrix * vec4(a_Position, 1.0));

	// note: techniquement il faudrait passer une normal matrix du C++ vers le GLSL
	// pour les raisons que l'on a vu en cours. A defaut on pourrait la calculer ici
	// mais les fonctions inverse() et transpose() n'existe pas dans toutes les versions d'OpenGL
	// on suppose ici que la matrice monde -celle appliquee a v_Position- est orthogonale (sans deformation des axes)
	v_Normal = mat3(u_WorldMatrix) * a_Normal;

	gl_Position = (u_ProjectionMatrix * u_ViewMatrix * u_WorldMatrix) * vec4(a_Position, 1.0);
}