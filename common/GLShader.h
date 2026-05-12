#pragma once

#include <cstdint>

class GLShader
{
private:
	// un programme fait le liens entre Vertex Shader et Fragment Shader
	uint32_t m_Program = 0;
	// Un Vertex Shader est execute pour chaque sommet (vertex)
	uint32_t m_VertexShader = 0;
	// Un Geometry Shader est execute pour chaque primitive
	uint32_t m_GeometryShader = 0;
	
	uint32_t m_ControlShader = 0; // hull shader
	uint32_t m_EvaluationShader = 0;
	
	// Un Fragment Shader est execute pour chaque "pixel"
	// lors de la rasterization/remplissage de la primitive
	uint32_t m_FragmentShader = 0;

	uint32_t m_ComputeShader = 0;
public:
	inline uint32_t GetProgram() { return m_Program; }

	bool LoadComputeShader(const char* filename);
	bool LoadVertexShader(const char* filename);
	bool LoadGeometryShader(const char* filename);
	bool LoadControlShader(const char* filename);
	bool LoadEvaluationShader(const char* filename);
	bool LoadFragmentShader(const char* filename);
	bool Create();
	void Destroy();
};