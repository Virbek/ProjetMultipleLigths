
//#include "stdafx.h"
#include "../common/GLShader.h"
//#define GLEW_STATIC
#include "GL/glew.h"

#include <fstream>
#include <iostream>

bool ValidateShader(const char* filename, GLuint shader)
{
	GLint compiled;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);

	if (!compiled)
	{
		GLint infoLen = 0;

		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLen);

		if (infoLen > 1)
		{
			char* infoLog = new char[1 + infoLen];

			glGetShaderInfoLog(shader, infoLen, NULL, infoLog);
			std::cout << "Error compiling shader \"" << filename << "\": " << infoLog << std::endl;

			delete[] infoLog;
		}

		// on supprime le shader object car il est inutilisable
		glDeleteShader(shader);

		return false;
	}

	return true;
}

bool ReadFile(const char* filename, std::ifstream&& stream, char** buffer)
{
	std::ifstream fin(filename, std::ios::in | std::ios::binary);
	if (!fin.is_open())
		return false;

	fin.seekg(0, std::ios::end);
	uint32_t length = (uint32_t)fin.tellg();
	fin.seekg(0, std::ios::beg);

	*buffer = new char[length + 1];
	(*buffer)[length] = '\0';
	fin.read(*buffer, length);

	stream = std::move(fin);
	return true;
}

uint32_t CompileShader(uint32_t type, const char* buffer)
{
	// 2. Creer le shader object
	uint32_t shader = glCreateShader(type);
	glShaderSource(shader, 1, &buffer, nullptr);
	// 3. Le compiler
	glCompileShader(shader);

	return shader;
}

bool GLShader::LoadVertexShader(const char* filename)
{
	// 1. Charger le fichier en memoire
	std::ifstream fin;
	char* buffer = nullptr;
	if (!ReadFile(filename, std::move(fin), &buffer))
		return false;

	// 2. Creer le shader object
	m_VertexShader = CompileShader(GL_VERTEX_SHADER, buffer);

	// 4. Nettoyer
	delete[] buffer;
	fin.close();	// non obligatoire ici
	
	// 5. 
	// verifie le status de la compilation
	return ValidateShader(filename, m_VertexShader);
}

bool GLShader::LoadComputeShader(const char* filename)
{
	// 1. Charger le fichier en memoire
	std::ifstream fin;
	char* buffer = nullptr;
	if (!ReadFile(filename, std::move(fin), &buffer))
		return false;

	// 2. Creer le shader object
	m_ComputeShader = CompileShader(GL_COMPUTE_SHADER, buffer);

	// 4. Nettoyer
	delete[] buffer;
	fin.close();	// non obligatoire ici

	// 5. 
	// verifie le status de la compilation
	return ValidateShader(filename, m_ComputeShader);
}

bool GLShader::LoadGeometryShader(const char* filename)
{
	// 1. Charger le fichier en memoire
	std::ifstream fin;
	char* buffer = nullptr;
	if (!ReadFile(filename, std::move(fin), &buffer))
		return false;

	// 2. Creer le shader object
	m_GeometryShader = CompileShader(GL_GEOMETRY_SHADER, buffer);

	// 4. Nettoyer
	delete[] buffer;
	fin.close();	// non obligatoire ici

	// 5. 
	// verifie le status de la compilation
	return ValidateShader(filename, m_GeometryShader);
}

bool GLShader::LoadControlShader(const char* filename)
{
	// 1. Charger le fichier en memoire
	std::ifstream fin;
	char* buffer = nullptr;
	if (!ReadFile(filename, std::move(fin), &buffer))
		return false;

	// 2. Creer le shader object
	m_ControlShader = CompileShader(GL_TESS_CONTROL_SHADER, buffer);

	// 4. Nettoyer
	delete[] buffer;
	fin.close();	// non obligatoire ici

	// 5. 
	// verifie le status de la compilation
	return ValidateShader(filename, m_ControlShader);
}

bool GLShader::LoadEvaluationShader(const char* filename)
{
	// 1. Charger le fichier en memoire
	std::ifstream fin;
	char* buffer = nullptr;
	if (!ReadFile(filename, std::move(fin), &buffer))
		return false;

	// 2. Creer le shader object
	m_EvaluationShader = CompileShader(GL_TESS_EVALUATION_SHADER, buffer);

	// 4. Nettoyer
	delete[] buffer;
	fin.close();	// non obligatoire ici

	// 5. 
	// verifie le status de la compilation
	return ValidateShader(filename, m_EvaluationShader);
}



bool GLShader::LoadFragmentShader(const char* filename)
{
	// 1. Charger le fichier en memoire
	std::ifstream fin;
	char* buffer = nullptr;
	if (!ReadFile(filename, std::move(fin), &buffer))
		return false;

	// 2. Creer le shader object
	m_FragmentShader = CompileShader(GL_FRAGMENT_SHADER, buffer);

	// 4. Nettoyer
	delete[] buffer;
	fin.close();	// non obligatoire ici
	
	// 5. 
	// verifie le status de la compilation
	return ValidateShader(filename, m_FragmentShader);
}

bool GLShader::Create()
{
	m_Program = glCreateProgram();
	if (m_ComputeShader)
		glAttachShader(m_Program, m_ComputeShader);
	if (m_VertexShader)
		glAttachShader(m_Program, m_VertexShader);
	if (m_GeometryShader)
		glAttachShader(m_Program, m_GeometryShader);
	if (m_FragmentShader)
		glAttachShader(m_Program, m_FragmentShader);
	if (m_ControlShader)
		glAttachShader(m_Program, m_ControlShader);
	if (m_EvaluationShader)
		glAttachShader(m_Program, m_EvaluationShader);
	glLinkProgram(m_Program);

	int32_t linked = 0;
	int32_t infoLen = 0;
	// verification du statut du linkage
	glGetProgramiv(m_Program, GL_LINK_STATUS, &linked);

	if (!linked)
	{
		glGetProgramiv(m_Program, GL_INFO_LOG_LENGTH, &infoLen);

		if (infoLen > 1)
		{
			char* infoLog = new char[infoLen + 1];

			glGetProgramInfoLog(m_Program, infoLen, NULL, infoLog);
			std::cout << "Erreur de lien du programme: " << infoLog << std::endl;

			delete(infoLog);
		}

		glDeleteProgram(m_Program);
		m_Program = 0;
		return false;
	}

	return true;
}

void GLShader::Destroy()
{
	glDetachShader(m_Program, m_FragmentShader);
	glDetachShader(m_Program, m_EvaluationShader);
	glDetachShader(m_Program, m_ControlShader);
	glDetachShader(m_Program, m_GeometryShader);
	glDetachShader(m_Program, m_VertexShader);
	glDetachShader(m_Program, m_ComputeShader);
	glDeleteShader(m_FragmentShader);
	glDeleteShader(m_EvaluationShader);
	glDeleteShader(m_ControlShader);
	glDeleteShader(m_GeometryShader);
	glDeleteShader(m_VertexShader);
	glDeleteShader(m_ComputeShader);
	glDeleteProgram(m_Program);
}

