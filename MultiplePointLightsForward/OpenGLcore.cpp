
#include "OpenGLcore.h"
#include <iostream>

uint32_t CreateBufferObject(BufferType type, const size_t size, const void* data, bool canChange)
{
	uint32_t BO;
	glGenBuffers(1, &BO);
	GLenum target;
	switch (type) 
	{
	case BufferType::IBO:
		target = GL_ELEMENT_ARRAY_BUFFER;
		break;
	default:
	case BufferType::VBO: 
		target = GL_ARRAY_BUFFER; 
		break;
	case BufferType::UBO:
		target = GL_UNIFORM_BUFFER;
		break;
	case BufferType::SSBO:
		target = GL_SHADER_STORAGE_BUFFER;
		break;
	}
	glBindBuffer(target, BO);
	glBufferData(target, size, data, canChange ? GL_STREAM_DRAW : GL_STATIC_DRAW);
	return BO;
}

static void GLAPIENTRY OpenGLDebugCallback(
	GLenum source, GLenum type, GLuint id, GLenum severity,
	GLsizei /*length*/, const GLchar* message, const void* /*userParam*/)
{
	// On filtre les NOTIFICATION pour ne pas noyer la console
	// (NVIDIA en envoie beaucoup, type "buffer will use VIDEO memory").
	if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
		return;

	const char* sourceStr = "?";
	switch (source) {
	case GL_DEBUG_SOURCE_API:             sourceStr = "API"; break;
	case GL_DEBUG_SOURCE_WINDOW_SYSTEM:   sourceStr = "WINDOW"; break;
	case GL_DEBUG_SOURCE_SHADER_COMPILER: sourceStr = "SHADER"; break;
	case GL_DEBUG_SOURCE_THIRD_PARTY:     sourceStr = "THIRD_PARTY"; break;
	case GL_DEBUG_SOURCE_APPLICATION:     sourceStr = "APP"; break;
	case GL_DEBUG_SOURCE_OTHER:           sourceStr = "OTHER"; break;
	}

	const char* typeStr = "?";
	switch (type) {
	case GL_DEBUG_TYPE_ERROR:               typeStr = "ERROR"; break;
	case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: typeStr = "DEPRECATED"; break;
	case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  typeStr = "UNDEFINED"; break;
	case GL_DEBUG_TYPE_PORTABILITY:         typeStr = "PORTABILITY"; break;
	case GL_DEBUG_TYPE_PERFORMANCE:         typeStr = "PERF"; break;
	case GL_DEBUG_TYPE_MARKER:              typeStr = "MARKER"; break;
	case GL_DEBUG_TYPE_PUSH_GROUP:          typeStr = "PUSH"; break;
	case GL_DEBUG_TYPE_POP_GROUP:           typeStr = "POP"; break;
	case GL_DEBUG_TYPE_OTHER:               typeStr = "OTHER"; break;
	}

	const char* sevStr = "?";
	switch (severity) {
	case GL_DEBUG_SEVERITY_HIGH:         sevStr = "HIGH"; break;
	case GL_DEBUG_SEVERITY_MEDIUM:       sevStr = "MEDIUM"; break;
	case GL_DEBUG_SEVERITY_LOW:          sevStr = "LOW"; break;
	case GL_DEBUG_SEVERITY_NOTIFICATION: sevStr = "NOTIF"; break;
	}

	std::cerr << "[GL " << sevStr << "][" << sourceStr << "/" << typeStr
		<< "] (id=" << id << ") " << message << std::endl;

	// En debug Windows, on peut declencher un breakpoint sur les erreurs graves
#if defined(_WIN32) && defined(_MSC_VER) && defined(_DEBUG)
	if (severity == GL_DEBUG_SEVERITY_HIGH) {
		__debugbreak();
	}
#endif
}

void EnableOpenGLDebug()
{
	// Verifie que l'extension est presente (presente sur tout GPU >= OpenGL 4.3).
	if (!GLEW_KHR_debug && !GLEW_ARB_debug_output)
	{
		std::cerr << "OpenGL debug output non disponible sur ce driver." << std::endl;
		return;
	}

	glEnable(GL_DEBUG_OUTPUT);
	// Mode synchrone => le callback est appele immediatement
	// (utile pour avoir une stack utile dans le debugger).
	glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

	glDebugMessageCallback(OpenGLDebugCallback, nullptr);

	// Active tous les messages (on filtre les NOTIFICATIONs dans le callback).
	glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);

	std::cout << "[GL] debug output active." << std::endl;
}

void DeleteBufferObject(uint32_t& BO) {
	glDeleteBuffers(1, &BO);
	BO = 0;
}

// notez que le format de donnee interne (GL_RGBA8) et image (GL_RGBA + GL_UNSIGNED_BYTE)
// sont predefinis. Idem pour le filtrage. A vous de generaliser cette fonction.
// Pensez egalement aux formats internes SRGB qui effectuent automatiquement la decompression du gamma
uint32_t CreateTextureRGBA(uint32_t width, uint32_t height, const void* data, ImageType type, bool enableMipmaps)
{
	uint32_t textureID;

	GLenum internalFormat = GL_RGBA8;
	if (type == ImageType::SRGB)
		internalFormat = GL_SRGB8_ALPHA8;

	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);
	glTexStorage2D(GL_TEXTURE_2D, 1, internalFormat, width, height);
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	if (enableMipmaps) {
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	}
	return textureID;
}

uint32_t CreateCubeTextureRGBA(uint32_t width, uint32_t height, ImageType type, bool enableMipmaps)
{
	GLenum internalFormat = GL_RGBA8;
	if (type == ImageType::SRGB)
		internalFormat = GL_SRGB8_ALPHA8;

	uint32_t textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

	glTexStorage2D(GL_TEXTURE_CUBE_MAP, 1, internalFormat, width, height);

	if (enableMipmaps) {
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		//glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
	}
	else {
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	}
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	return textureID;
}

bool LoadCubeFaceRGBA(uint32_t textureID, int face, uint32_t width, uint32_t height, const uint8_t* data, bool enableMipmaps)
{
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
	glTexSubImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, data);
	if (enableMipmaps)
		glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
	return true;
}