//
//
//

#include "OpenGLcore.h"
#include <GLFW/glfw3.h>

// les repertoires d'includes sont:
// ../libs/glfw-3.3/include			fenetrage
// ../libs/glew-2.1.0/include		extensions OpenGLstruct ViewProj
// ../libs/stb						gestion des images (entre autre)

// les repertoires des libs sont (en 64-bit):
// ../libs/glfw-3.3/lib-vc2015
// ../libs/glew-2.1.0/lib/Release/x64

// Pensez a copier les dll dans le repertoire x64/Debug, cad:
// glfw-3.3/lib-vc2015/glfw3.dll
// glew-2.1.0/bin/Release/x64/glew32.dll		si pas GLEW_STATIC

// _WIN32 indique un programme Windows
// _MSC_VER indique la version du compilateur VC++
#if defined(_WIN32) && defined(_MSC_VER)
#pragma comment(lib, "glfw3dll.lib")
#pragma comment(lib, "glew32.lib")			// glew32s.lib si GLEW_STATIC autrement glew32.lib
#pragma comment(lib, "opengl32.lib")
//#pragma comment(lib, "libfbxsdk.lib") // si vous avez installe le FBX SDK vous pouvez utiliser le code dans mesh.cpp
#elif defined(__APPLE__)
#elif defined(__linux__)
#endif

#include <iostream>
#include <fstream>
#include <cmath>

#include "../common/GLShader.h"
#include "mat4.h"
#include "Texture.h"
#include "Mesh.h"
#include "Framebuffer.h"

#include "RoomAndLight.h"

glm::mat4 Walls::worldMatrix = glm::mat4(1.0f);
GLuint Walls::textures[3];

struct ViewProj
{
	glm::mat4 viewMatrix{};
	glm::mat4 projectionMatrix{};
};

struct LightDynamicsGPU
{
	glm::vec3 velocity{ 0.f };
	float     radius{ 1.f };
};

static void BuildUnitSphere(std::vector<glm::vec3>& positions,
	std::vector<uint32_t>& indices,
	int slices = 16, int stacks = 12)
{
	positions.clear();
	indices.clear();
	for (int i = 0; i <= stacks; ++i)
	{
		float v = float(i) / stacks;
		float phi = v * 3.14159265f;
		for (int j = 0; j <= slices; ++j)
		{
			float u = float(j) / slices;
			float theta = u * 2.f * 3.14159265f;
			glm::vec3 p{
				std::sin(phi) * std::cos(theta),
				std::cos(phi),
				std::sin(phi) * std::sin(theta)
			};
			positions.push_back(p);
		}
	}
	// Indices pour un rendu en GL_LINES : 4 aretes par quad.
	for (int i = 0; i < stacks; ++i)
	{
		for (int j = 0; j < slices; ++j)
		{
			uint32_t a = i * (slices + 1) + j;
			uint32_t b = a + slices + 1;
			indices.push_back(a);     indices.push_back(a + 1);
			indices.push_back(a + 1); indices.push_back(b + 1);
			indices.push_back(b + 1); indices.push_back(b);
			indices.push_back(b);     indices.push_back(a);
		}
	}
}

struct Application
{
	std::vector<Mesh> objects;
	uint32_t quadVAO;

	GLShader opaqueShader;
	GLShader copyShader;			// remplace glBlitFrameBuffer
	GLShader lightSphereShader;
	GLShader lightUpdateShader;

	// dimensions du back buffer / Fenetre
	int32_t width = 0;
	int32_t height = 0;

	uint32_t MatricesUBO = 0;
	uint32_t LightsSSBO = 0;
	uint32_t LightDynamicsSSBO = 0;

	static constexpr uint32_t LIGHT_COUNT = 2048;
	uint32_t lightSphereVAO = 0;
	uint32_t lightSphereVBO = 0;
	uint32_t lightSphereIBO = 0;
	uint32_t lightSphereIndexCount = 0;
	bool showLightSpheres = true;
	bool useComputeShader = true;
	std::vector<Light> lights;
	std::vector<SphereLight> sphereLights;

	Framebuffer offscreenBuffer;	// rendu hors ecran

	void Initialize()
	{
		// init standard :

		GLenum error = glewInit();
		if (error != GLEW_OK) {
			std::cout << "erreur d'initialisation de GLEW!"
				<< std::endl;
		}

		std::cout << "Version : " << glGetString(GL_VERSION) << std::endl;
		std::cout << "Vendor : " << glGetString(GL_VENDOR) << std::endl;
		std::cout << "Renderer : " << glGetString(GL_RENDERER) << std::endl;

		EnableOpenGLDebug();

		// on utilise un texture manager afin de ne pas recharger une texture deja en memoire
		// de meme on va definir une ou plusieurs textures par defaut
		Texture::SetupManager();

		opaqueShader.LoadVertexShader("opaque.vs.glsl");
		opaqueShader.LoadFragmentShader("opaque.fs.glsl");
		opaqueShader.Create();
		copyShader.LoadVertexShader("copy.vs.glsl");
		copyShader.LoadFragmentShader("copy.fs.glsl");
		copyShader.Create();

		int32_t program = opaqueShader.GetProgram();
		glUseProgram(program);
		// on connait deja les attributs que l'on doit assigner dans le shader
		int32_t positionLocation = 0;	// glGetAttribLocation(program, "a_Position");
		int32_t normalLocation = 1;		// glGetAttribLocation(program, "a_Normal");
		int32_t texcoordsLocation = 2;	// glGetAttribLocation(program, "a_TexCoords");
		
		// prepare les donnees des lumieres ponctuelles

		lights.resize(LIGHT_COUNT);

		sphereLights.resize(lights.size());
		for (uint32_t index = 0; index < sphereLights.size(); ++index)
		{
			sphereLights[index].initialize(lights[index]);
		}

		// murs

		Walls::LoadTextures();

		{
			RoomData roomData;
			objects.push_back({});
			Mesh& room = objects.back();

			room.meshCount = 1;
			room.meshes = new SubMesh[room.meshCount](); // parentheses pour init a zero
			SubMesh& submesh = room.meshes[0];
			submesh.materialId = -1; // material par defaut
			glGenBuffers(1, &submesh.VBO);
			glBindBuffer(GL_ARRAY_BUFFER, submesh.VBO);
			glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * RoomData::VERTEXCOUNT, roomData.vertices, GL_STATIC_DRAW);
		}

		// creation des VAO
		// TODO: chargez des OBJ, FBX etc avec n'importe qu'elle bibliotheque
		for (auto & object : objects)
		{
			for (int i = 0 ; i < object.meshCount; i++)
			{
				SubMesh& mesh = object.meshes[i];

				glGenVertexArrays(1, &mesh.VAO);
				glBindVertexArray(mesh.VAO);

				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.IBO); // mesh.IBO = 0 si pas d'indices

				glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
				// Specifie la structure des donnees envoyees au GPU
				glVertexAttribPointer(positionLocation, 3, GL_FLOAT, false, sizeof(Vertex), 0);
				glVertexAttribPointer(normalLocation, 3, GL_FLOAT, false, sizeof(Vertex), (void*)offsetof(Vertex, normal));
				glVertexAttribPointer(texcoordsLocation, 2, GL_FLOAT, false, sizeof(Vertex), (void*)offsetof(Vertex, texcoords));
				// indique que les donnees sont sous forme de tableau
				glEnableVertexAttribArray(positionLocation);
				glEnableVertexAttribArray(normalLocation);
				glEnableVertexAttribArray(texcoordsLocation);
			}
		}
		glBindVertexArray(0);

		// pour nos matrices partagees
		MatricesUBO = CreateBufferObject(BufferType::UBO, sizeof(ViewProj), nullptr, true);
		glBindBufferBase(GL_UNIFORM_BUFFER, 0, MatricesUBO);

		// pour le rendu hors ecran
		offscreenBuffer.CreateFramebuffer(width, height, true);
		
		{
			const vec2 quad[] = { {-1.f, 1.f}, {-1.f, -1.f}, {1.f, 1.f}, {1.f, -1.f} };

			// VAO du carré plein ecran pour le shader de copie
			glGenVertexArrays(1, &quadVAO);
			glBindVertexArray(quadVAO);
			uint32_t vbo = CreateBufferObject(BufferType::VBO, sizeof(quad), quad);

			program = copyShader.GetProgram();
			glUseProgram(program);
			int32_t positionLocation = glGetAttribLocation(program, "a_Position");
			glVertexAttribPointer(positionLocation, 2, GL_FLOAT, false, sizeof(vec2), 0);
			glEnableVertexAttribArray(positionLocation);

			// maintenant que le VAO a enregistre le detail des attributs ainsi que la reference du VBO
			// on peut supprimer ce dernier car il ne nous servira plus de maniere explicite
			// attention a toujours desactiver les VAO avant d'agir sur un BO
			glBindVertexArray(0);
			DeleteBufferObject(vbo);
		}

		// creation du buffer stockant les lights
		LightsSSBO = CreateBufferObject(BufferType::SSBO, sizeof(Light) * lights.size(), lights.data(), true);
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, LightsSSBO);

		{
			std::vector<LightDynamicsGPU> dynamics(lights.size());
			for (size_t i = 0; i < lights.size(); ++i)
			{
				dynamics[i].velocity = sphereLights[i].velocity;
				dynamics[i].radius = sphereLights[i].radius;
			}
			LightDynamicsSSBO = CreateBufferObject(BufferType::SSBO,
				sizeof(LightDynamicsGPU) * dynamics.size(), dynamics.data(), true);
			glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, LightDynamicsSSBO);
		}

		{
			std::vector<glm::vec3> spherePos;
			std::vector<uint32_t> sphereIdx;
			BuildUnitSphere(spherePos, sphereIdx);
			lightSphereIndexCount = (uint32_t)sphereIdx.size();

			glGenVertexArrays(1, &lightSphereVAO);
			glBindVertexArray(lightSphereVAO);

			lightSphereVBO = CreateBufferObject(BufferType::VBO,
				spherePos.size() * sizeof(glm::vec3), spherePos.data());
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), 0);
			glEnableVertexAttribArray(0);

			lightSphereIBO = CreateBufferObject(BufferType::IBO,
				sphereIdx.size() * sizeof(uint32_t), sphereIdx.data());

			glBindVertexArray(0);
		}

		
		lightSphereShader.LoadVertexShader("lightSphere.vs.glsl");
		lightSphereShader.LoadFragmentShader("lightSphere.fs.glsl");
		lightSphereShader.Create();

		lightUpdateShader.LoadComputeShader("lightUpdate.cs.glsl");
		lightUpdateShader.Create();

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glUseProgram(0);
}

	// la scene est rendue hors ecran
	void RenderSceneOffscreen()
	{
		glBindFramebuffer(GL_FRAMEBUFFER, offscreenBuffer.FBO);
		glViewport(0, 0, offscreenBuffer.width, offscreenBuffer.height);

		glClearColor(0.973f, 0.514f, 0.475f, 1.f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Defini le viewport en pleine fenetre
		glViewport(0, 0, width, height);

		// En 3D il est usuel d'activer le depth test pour trier les faces, et cacher les faces arrières
		// Par défaut OpenGL considère que les faces anti-horaires sont visibles (Counter Clockwise, CCW)
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);

		uint32_t program = opaqueShader.GetProgram();
		glUseProgram(program);

		// calcul des matrices model (une simple rotation), view (une translation inverse) et projection
		// ces matrices sont communes à tous les SubMesh
		mat4 world(1.f);
		
		world = glm::rotate(world, (float)glfwGetTime(), vec3{ 0.f, 1.f, 0.f });
		
		static constexpr int VIEWMATRIX = 0;
		static constexpr int PROJMATRIX = 1;
		ViewProj matrices;

		vec3 position = { 0.f, 15.f, 30.f };

		// position de la camera
		int32_t camPosLocation = 1;// glGetUniformLocation(program, "u_CameraPosition");
		glUniform3fv(camPosLocation, 1, &position.x);

		matrices.viewMatrix = glm::lookAt(position, vec3{0.f, 0.f, 0.f}, vec3{0.f, 1.f, 0.f});
		matrices.projectionMatrix = glm::perspectiveFov(45.f, (float)width, (float)height, 0.1f, 1000.f);
		
		glBindBufferBase(GL_UNIFORM_BUFFER, 0, MatricesUBO);
		glBindBuffer(GL_UNIFORM_BUFFER, MatricesUBO);
		glBufferData(GL_UNIFORM_BUFFER, sizeof(ViewProj), &matrices, GL_STREAM_DRAW);

		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, LightsSSBO);
		if (!useComputeShader)
		{
			glBindBuffer(GL_SHADER_STORAGE_BUFFER, LightsSSBO);
			glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(Light) * lights.size(), lights.data());
		}

		int32_t lightCountLocation = 2;// glGetUniformLocation(program, "u_lightCount");
		glUniform1ui(lightCountLocation, (uint)lights.size());

		int32_t worldLocation = 0;// glGetUniformLocation(program, "u_WorldMatrix");
		glUniformMatrix4fv(worldLocation, 1, false, glm::value_ptr(world));

		// On va maintenant affecter les valeurs du matériau à chaque SubMesh
		// On peut éventuellement optimiser cette boucle en triant les SubMesh par materialID
		// On ne devra modifier les uniformes que lorsque le materialID change
		int32_t ambientLocation = glGetUniformLocation(program, "u_Material.AmbientColor");
		int32_t diffuseLocation = glGetUniformLocation(program, "u_Material.DiffuseColor");
		int32_t specularLocation = glGetUniformLocation(program, "u_Material.SpecularColor");
		int32_t shininessLocation = glGetUniformLocation(program, "u_Material.Shininess");

		// on indique au shader que l'on va bind la texture diffuse sur le sampler 0 (TEXTURE0)
		int32_t samplerLocation = glGetUniformLocation(program, "u_DiffuseTexture");
		glUniform1i(samplerLocation, 0);

		for (const auto& object : objects)
		{
			for (uint32_t i = 0; i < object.meshCount; i++)
			{
				SubMesh& mesh = object.meshes[i];
				Material& mat = mesh.materialId > -1 ? object.materials[mesh.materialId] : Material::defaultMaterial;
				glUniform3fv(ambientLocation, 1, &mat.ambientColor.x);
				glUniform3fv(diffuseLocation, 1, &mat.diffuseColor.x);
				glUniform3fv(specularLocation, 1, &mat.specularColor.x);
				glUniform1f(shininessLocation, mat.shininess);

				// glActiveTexture() n'est pas strictement requis ici car nous n'avons qu'une seule texture pour le moment
				glActiveTexture(GL_TEXTURE0);
				glBindTexture(GL_TEXTURE_2D, mat.diffuseTexture);

				glActiveTexture(GL_TEXTURE1);
				glBindTexture(GL_TEXTURE_2D, mat.specularTexture);

				glActiveTexture(GL_TEXTURE2);
				glBindTexture(GL_TEXTURE_2D, mat.normalTexture);

				// bind implicitement les VBO et IBO rattaches, ainsi que les definitions d'attributs
				glBindVertexArray(mesh.VAO);
				// dessine les triangles
				if (mesh.indicesCount) {
					glDrawElements(GL_TRIANGLES, mesh.indicesCount, GL_UNSIGNED_INT, 0);
				}
				else {
#if 0
					glDrawArrays(GL_TRIANGLES, 0, mesh.verticesCount);
#else
					// code specifique a la room pour l'instant, todo: generaliser
					glActiveTexture(GL_TEXTURE2);
					// la texture #1 est la normal map par defaut
					// todo: ajouter des normal maps
					glBindTexture(GL_TEXTURE_2D, Texture::textures[1].id);
					glActiveTexture(GL_TEXTURE1);
					glBindTexture(GL_TEXTURE_2D, 0);

					// todo: separer en 6 submeshes (mais 1 seul VBO) avec des materiaux differents
					glActiveTexture(GL_TEXTURE0);
					auto startIndex = 6;
					uint32 wallCount = 3; // 4 murs
					glBindTexture(GL_TEXTURE_2D, Walls::textures[Walls::gWallTexture]);
					glDrawArrays(GL_TRIANGLES, startIndex, 6 * wallCount); startIndex += 6 * wallCount;	// 4 murs
					glBindTexture(GL_TEXTURE_2D, Walls::textures[Walls::gCeilingTexture]);
					glDrawArrays(GL_TRIANGLES, startIndex, 6); startIndex += 6;	// plafond
					glBindTexture(GL_TEXTURE_2D, Walls::textures[Walls::gFloorTexture]);
					glDrawArrays(GL_TRIANGLES, startIndex, 6); startIndex += 6;	// sol
#endif
				}
			}
		}
	}

	void DispatchLightUpdate(float dt)
	{
		uint32_t program = lightUpdateShader.GetProgram();
		glUseProgram(program);

		glUniform1f(0, dt);
		glUniform3f(1,
			RoomData::ROOM_SIZE_X_HALF,
			RoomData::ROOM_SIZE_Y_HALF,
			RoomData::ROOM_SIZE_Z_HALF);

		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, LightsSSBO);
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, LightDynamicsSSBO);

		const uint32_t LOCAL_SIZE = 64;
		uint32_t groups = ((uint32_t)lights.size() + LOCAL_SIZE - 1) / LOCAL_SIZE;
		glDispatchCompute(groups, 1, 1);

		glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);

		glUseProgram(0);
	}

	void Update(float elapsedTime)
	{
		if (elapsedTime > 1.f / 10.f) elapsedTime = 1.f / 10.f;

		if (useComputeShader)
		{
			DispatchLightUpdate(elapsedTime);
		}
		else
		{
			for (uint32_t index = 0; index < sphereLights.size(); ++index)
			{
				sphereLights[index].update(elapsedTime);
				lights[index].position = sphereLights[index].position;
			}
		}
	}

	void RenderLightSpheres()
	{
		if (!showLightSpheres)
			return;

		glBindFramebuffer(GL_FRAMEBUFFER, offscreenBuffer.FBO);
		glViewport(0, 0, offscreenBuffer.width, offscreenBuffer.height);
		glEnable(GL_DEPTH_TEST);
		glDisable(GL_CULL_FACE);

		uint32_t program = lightSphereShader.GetProgram();
		glUseProgram(program);

		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, LightsSSBO);

		glBindVertexArray(lightSphereVAO);
		glDrawElementsInstanced(GL_LINES, lightSphereIndexCount,
			GL_UNSIGNED_INT, nullptr, (GLsizei)lights.size());
		glBindVertexArray(0);

		glEnable(GL_CULL_FACE);
	}

	void Render()
	{
		// force le framebuffer sRGB (pas necessaire ici, fait dans le shader)
		//glEnable(GL_FRAMEBUFFER_SRGB);

		// Rendu 3D hors ecran ---

		glEnable(GL_DEPTH_TEST);	// Active le test de profondeur (3D)
		
		RenderSceneOffscreen();

		RenderLightSpheres();

		// Rendu 2D vers le backbuffer (simple copie ici) ---

		glDisable(GL_DEPTH_TEST);	// desactive le test de profondeur (2D)
		
		// on va maintenant dessiner un quadrilatere plein ecran
		// pour copier (sampler et inscrire dans le back-buffer) le color buffer du FBO
		//Framebuffer::RenderToBackBuffer(width, height);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, width, height);

		uint32_t program = copyShader.GetProgram();
		glUseProgram(program);
		
		// on indique au shader que l'on va bind la texture sur le sampler 0 (TEXTURE0)
		// pas necessaire techniquement car c'est le sampler par defaut
		int32_t samplerLocation = glGetUniformLocation(program, "u_Texture");
		glUniform1i(samplerLocation, 0);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, offscreenBuffer.colorBuffer);

		glBindVertexArray(quadVAO);
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

		auto worldLocation = glGetUniformLocation(program, "u_worldMatrix");
		glm::mat4& transform = Walls::worldMatrix;
		glUniformMatrix4fv(worldLocation, 1, GL_FALSE, glm::value_ptr(transform));
	}

	void Resize(int w, int h)
	{
		if (width != w || height != h)
		{
			width = w;
			height = h;
			// le plus simple est de detruire et recreer tout
			offscreenBuffer.DestroyFramebuffer();
			offscreenBuffer.CreateFramebuffer(width, height, true);
		}
	}

	void Shutdown()
	{
		glDeleteBuffers(1, &LightsSSBO);
		glDeleteBuffers(1, &LightDynamicsSSBO);
		glDeleteVertexArrays(1, &lightSphereVAO);
		glDeleteBuffers(1, &lightSphereVBO);
		glDeleteBuffers(1, &lightSphereIBO);

		glDeleteTextures(3, Walls::textures);

		glDeleteVertexArrays(1, &quadVAO);
		quadVAO = 0;
		
		for (auto& object : objects)
			object.Destroy();

		// On n'oublie pas de détruire les objets OpenGL

		Texture::PurgeTextures();
		
		copyShader.Destroy();
		opaqueShader.Destroy();
		lightSphereShader.Destroy();
		lightUpdateShader.Destroy();
	}
};


void ResizeCallback(GLFWwindow* window, int w, int h)
{
	Application* app = (Application *)glfwGetWindowUserPointer(window);
	app->Resize(w, h);
}

void MouseCallback(GLFWwindow* , int, int, int) {

}

void KeyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/)
{
	if (action != GLFW_PRESS) return;
	Application* app = (Application*)glfwGetWindowUserPointer(window);
	if (!app) return;
	if (key == GLFW_KEY_V) {
		app->showLightSpheres = !app->showLightSpheres;
		std::cout << "Spheres d'influence : " << (app->showLightSpheres ? "ON" : "OFF") << std::endl;
	}
	else if (key == GLFW_KEY_C) {
		app->useComputeShader = !app->useComputeShader;
		std::cout << "Update lumieres : " << (app->useComputeShader ? "COMPUTE (GPU)" : "CPU") << std::endl;
	}
	else if (key == GLFW_KEY_ESCAPE) {
	}
}


	int main(int argc, const char* argv[])
	{
		GLFWwindow* window;

		/* Initialize the library */
		if (!glfwInit())
			return -1;

		glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		/* Create a windowed mode window and its OpenGL context */
		window = glfwCreateWindow(960, 720, "multiple point lights (forward rendering)", NULL, NULL);
		if (!window)
		{
			glfwTerminate();
			return -1;
		}

		Application app;

		/* Make the window's context current */
		glfwMakeContextCurrent(window);

		// Passe l'adresse de notre application a la fenetre
		glfwSetWindowUserPointer(window, &app);

		// inputs
		glfwSetMouseButtonCallback(window, MouseCallback);
		glfwSetKeyCallback(window, KeyCallback);
		glfwSetWindowUserPointer(window, &app);

		// recuperation de la taille de la fenetre
		glfwGetWindowSize(window, &app.width, &app.height);

		// definition de la fonction a appeler lorsque la fenetre est redimensionnee
		// c'est necessaire afin de redimensionner egalement notre FBO
		glfwSetWindowSizeCallback(window, &ResizeCallback);

		double currentTime = glfwGetTime();
		double previousTime = currentTime;

		// toutes nos initialisations vont ici
		app.Initialize();

		/* Loop until the user closes the window */
		while (!glfwWindowShouldClose(window))
		{
			/* Render here */
			glfwGetWindowSize(window, &app.width, &app.height);

			currentTime = glfwGetTime();
			float elapsedTime = static_cast<float>(currentTime - previousTime);
			previousTime = currentTime;

			char windowTitle[256];
			float fps = 1.0f / elapsedTime;
			sprintf_s(windowTitle, 256, "Forward | %u lights | %s | %.1f fps   (V=spheres, C=compute toggle)",
				(unsigned)app.lights.size(),
				app.useComputeShader ? "GPU compute" : "CPU update",
				fps);
			glfwSetWindowTitle(window, windowTitle);

			app.Update(elapsedTime);

			app.Render();

			/* Swap front and back buffers */
			glfwSwapBuffers(window);

			/* Poll for and process events */
			glfwPollEvents();
		}

		// ne pas oublier de liberer la memoire etc...
		app.Shutdown();

		glfwTerminate();
		return 0;
	}