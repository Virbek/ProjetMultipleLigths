#version 450

in vec3 v_Position;
in vec3 v_Normal;
in vec2 v_TexCoords;

out vec4 o_FragColor;

// todo : UBO
struct Material 
{
	vec3 AmbientColor;
	vec3 DiffuseColor;
	vec3 SpecularColor;
	float Shininess;
};
uniform Material u_Material;

layout(location = 1) uniform vec3 u_CameraPosition;

struct Light
{
	vec3 position;
	float range;
	vec3 color;
	float intensity;
};

// l'alignement par defaut avec std140 est 16 octets (4 float)
layout(binding = 1, std430) readonly buffer Lights
{
	Light lights[];
};
layout(location = 2) uniform uint u_lightCount;

// les valeurs de "binding" des textures sont differentes de celles UBO
layout(binding = 0) uniform sampler2D u_DiffuseTexture;
layout(binding = 1) uniform sampler2D u_SpecularTexture;



// calcul du facteur diffus, suivant la loi du cosinus de Lambert
float Lambert(vec3 N, vec3 L)
{
	return max(0.0, dot(N, L));
}

// calcul du facteur speculaire, methode de Phong
float Phong(vec3 N, vec3 L, vec3 V, float shininess)
{
	// reflexion du vecteur incident I (I = -L)
	// suivant la loi de ibn Sahl / Snell / Descartes
	vec3 R = reflect(-L, N);
	return pow(max(0.0, dot(R, V)), shininess);
}

// calcul du facteur speculaire, methode Blinn-Phong
float BlinnPhong(vec3 N, vec3 L, vec3 V, float shininess)
{
	// reflexion inspire du modele micro-facette (H approxime la normale de la micro-facette)
	vec3 H = normalize(L + V);
	return pow(max(0.0, dot(N, H)), shininess);
}

void main(void)
{
	const float attenuation = 1.0; // on suppose une attenuation faible ici
	// theoriquement, l'attenuation naturelle est proche de 1 / distance²

	vec3 N = normalize(v_Normal);
	vec3 V = normalize(u_CameraPosition - v_Position);

	vec4 baseTexel = texture(u_DiffuseTexture, v_TexCoords);

	// decompression gamma, les couleurs des texels ont ete specifies dans l'espace colorimetrique
	// du moniteur (en sRGB) il faut donc convertir en RGB lineaire pour que les maths soient corrects
	// il faut de preference utiliser le hardware pour cette conversion 
	// ce qui peut se faire pour chaque texture en specifiant le(s) format(s) interne(s) GL_SRGB8(_ALPHA8)
	//baseTexel.rgb = pow(baseTexel.rgb, vec3(2.2));
	vec3 baseColor = baseTexel.rgb;

	// SPECULAR MAP
	// notez le .r car on ne lit qu'un seul canal
	float specularIntensity = texture(u_SpecularTexture, v_TexCoords).r;

	vec3 directColor = vec3(0.0);
	for (uint i = 0; i < u_lightCount; i++)
	{
		vec3 L = (lights[i].position - v_Position);
		float dist = length(L);
		if (dist > lights[i].range)
			continue;

		L /= dist;
		vec3 lightColor = lights[i].color;// * lights[i].intensity;

		// les couleurs diffuse et speculaire traduisent l'illumination directe de l'objet
		vec3 diffuseColor = baseColor * u_Material.DiffuseColor * Lambert(N, L);
		vec3 specularColor = u_Material.SpecularColor * Phong(N, L, V, u_Material.Shininess);

		specularColor *= specularIntensity;

		directColor += (diffuseColor + specularColor) * lightColor * attenuation;
	}

	// la couleur ambiante traduit une approximation de l'illumination indirecte de l'objet
	vec3 ambientColor = baseColor * u_Material.AmbientColor;
	vec3 indirectColor = ambientColor;

	vec3 color = directColor + indirectColor;
	
	// correction gamma (pas necessaire ici si glEnable(GL_FRAMEBUFFER_SRGB))
	color = pow(color, vec3(1.0 / 2.2));

	o_FragColor = vec4(directColor, 1.0);
}