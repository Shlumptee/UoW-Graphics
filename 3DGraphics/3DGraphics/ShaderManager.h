#pragma once

#include "Core.h"

#include <map>
#include <iostream>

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
		HRESULT hr = D3DCompile(filename.c_str(), strlen(filename.c_str()), NULL,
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


};