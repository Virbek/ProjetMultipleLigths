#pragma once

#include <cstdint>

// todo: mettre dans un fichier common
//#define GLEW_STATIC
#include <GL/glew.h>

enum class BufferType : uint32_t
{
	VBO,
	IBO,
	UBO,
	SSBO,	
	BufferType_MAX
};

uint32_t CreateBufferObject(BufferType type, const size_t size, const void* data, bool canChange = false);

void DeleteBufferObject(uint32_t& BO);
void EnableOpenGLDebug();

enum class ImageType : uint32_t
{
	SRGB,
	RGBA,
	ImageType_MAX
};

// notez que le format de donnee interne (GL_RGBA8) et image (GL_RGBA + GL_UNSIGNED_BYTE)
// sont predefinis. Idem pour le filtrage qui est bilineaire. A vous de generaliser cette fonction.
// Pensez egalement aux formats internes SRGB qui effectuent automatiquement la decompression du gamma
uint32_t CreateTextureRGBA(const uint32_t width, const uint32_t height, const void* data, ImageType type = ImageType::SRGB, bool enableMipmaps = false);
uint32_t CreateCubeTextureRGBA(uint32_t width, uint32_t height, ImageType type = ImageType::SRGB, bool enableMipmaps = false);
bool LoadCubeFaceRGBA(uint32_t textureID, int face, uint32_t width, uint32_t height, const uint8_t* data, bool enableMipmaps = false);
