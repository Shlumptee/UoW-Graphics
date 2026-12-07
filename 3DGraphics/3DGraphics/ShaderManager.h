#pragma once

#include "Core.h"

#include <map>
#include <iostream>
#include <sstream>
#include <fstream>

class ShaderManager
{
public:
	std::map<std::string, ID3DBlob*> shaders;

	ID3DBlob* Load(Core* core, std::string filename, std::string entryPoint, std::string shaderModel)
	{
		std::string key = filename + entryPoint + shaderModel;
		if (shaders.find(key) != shaders.end())
		{
			return shaders.find(key)->second;
		}
		ID3DBlob* shaderBlob;
		ID3DBlob* errorBlob;
		std::string shaderSource = ReadShader(filename);
		HRESULT hr = D3DCompile(shaderSource.c_str(), shaderSource.length(), NULL,
			NULL, NULL, entryPoint.c_str(), shaderModel.c_str(), 0, 0, &shaderBlob, &errorBlob);
		if (FAILED(hr))
		{
			if (errorBlob)
			{
				MessageBoxA(NULL, (char*)errorBlob->GetBufferPointer(), "Shader compilation error", 0);
				errorBlob->Release();
			}
			else
			{
				MessageBoxA(NULL, filename.c_str(), "Shader compilation error", 0);
			}
			exit(0);
		}
		shaders[key] = shaderBlob;
		return shaderBlob;
	}

	std::string ReadShader(std::string filename)
	{
		std::ifstream file(filename);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}
};