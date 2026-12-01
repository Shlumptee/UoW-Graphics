#pragma once

#include "Mesh.h"
#include <iostream>
#include <sstream>
#include <fstream>

class PlaneMesh
{
public:
	VertexLayoutClass mesh;
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;
	PSOManager psos;
	ConstantBuffer constantBuffer;

	std::vector<ConstantBuffer> vsConstantBuffers;
	std::vector<ConstantBuffer> psConstantBuffers;

	Matrix planeWorld;

	STATIC_VERTEX addVertex(Vector3 p, Vector3 n, float tu, float tv)
	{
		STATIC_VERTEX v;
		v.pos = p;
		v.normal = n;
		v.tangent = Vector4(0, 0, 0, 1.0f); // For now
		v.tu = tu;
		v.tv = tv;
		return v;
	}
	PlaneMesh()
	{
	}

	void Init(Core* core)
	{
		planeWorld.Identity();
		std::vector <STATIC_VERTEX > vertices;
		vertices.push_back(addVertex(Vector3(-15, 0, -15), Vector3(0, 1, 0), 0, 0));
		vertices.push_back(addVertex(Vector3(15, 0, -15), Vector3(0, 1, 0), 1, 0));
		vertices.push_back(addVertex(Vector3(-15, 0, 15), Vector3(0, 1, 0), 0, 1));
		vertices.push_back(addVertex(Vector3(15, 0, 15), Vector3(0, 1, 0), 1, 1));
		std::vector <unsigned int > indices;
		indices.push_back(2); indices.push_back(1); indices.push_back(0);
		indices.push_back(1); indices.push_back(2); indices.push_back(3);
		mesh.init(core, vertices, indices);
	}

	std::string ReadShader(std::string filename)
	{
		std::ifstream file(filename);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	void Compile(Core* core, std::string vertexShaderStr, std::string pixelShaderStr)
	{
		ID3DBlob* status;
		HRESULT hr = D3DCompile(vertexShaderStr.c_str(), strlen(vertexShaderStr.c_str()), NULL,
			NULL, NULL, "VS", "vs_5_0", 0, 0, &vertexShader, &status);

		if (FAILED(hr))
		{
			MessageBoxA(NULL, (char*)status->GetBufferPointer(), "Vertex compilation failed", 0);
			exit(0);
		}

		hr = D3DCompile(pixelShaderStr.c_str(), strlen(pixelShaderStr.c_str()), NULL, NULL,
			NULL, "PS", "ps_5_0", 0, 0, &pixelShader, &status);

		if (FAILED(hr))
		{
			MessageBoxA(NULL, (char*)status->GetBufferPointer(), "Pixel compilation failed", 0);
			exit(0);
		}

		ReflectShader(core, vertexShader, vsConstantBuffers);
		ReflectShader(core, pixelShader, psConstantBuffers);

		Init(core);
		psos.createPSO(core, "Plane", vertexShader, pixelShader, mesh.inputLayoutDesc);
	}

	void ReflectShader(Core* core, ID3DBlob* shader, std::vector<ConstantBuffer>& constantBuffers)
	{
		ID3D12ShaderReflection* reflection = nullptr;
		D3DReflect(shader->GetBufferPointer(), shader->GetBufferSize(), IID_PPV_ARGS(&reflection));
		D3D12_SHADER_DESC desc;
		reflection->GetDesc(&desc);

		for (int i = 0; i < desc.ConstantBuffers; i++)
		{
			ConstantBuffer buffer;
			ID3D12ShaderReflectionConstantBuffer* constantBuffer = reflection->GetConstantBufferByIndex(i);
			D3D12_SHADER_BUFFER_DESC cbDesc;
			constantBuffer->GetDesc(&cbDesc);
			buffer.name = cbDesc.Name;
			buffer.init(core, cbDesc.Size);
			unsigned int totalSize = 0;
			for (int j = 0; j < cbDesc.Variables; j++)
			{
				ID3D12ShaderReflectionVariable* var = constantBuffer->GetVariableByIndex(j);
				D3D12_SHADER_VARIABLE_DESC vDesc;
				var->GetDesc(&vDesc);
				ConstantBufferVariable bufferVariable;
				bufferVariable.offset = vDesc.StartOffset;
				bufferVariable.size = vDesc.Size;
				buffer.constantBufferData.insert({ vDesc.Name , bufferVariable });
				totalSize += bufferVariable.size;
			}

			constantBuffers.push_back(buffer);
		}
	}

	void draw(Core* core, Matrix* VP)
	{
		core->beginRenderPass();

		for (int i = 0; i < vsConstantBuffers.size(); i++)
		{
			vsConstantBuffers[i].update("W", &planeWorld);
			vsConstantBuffers[i].update("VP", VP);
		}

		apply(core);
		psos.bind(core, "Plane");
		mesh.draw(core);
	}

	void apply(Core* core)
	{
		for (int i = 0; i < vsConstantBuffers.size(); i++)
		{
			core->GetCommandList()->SetGraphicsRootConstantBufferView(0, vsConstantBuffers[i].getGPUAddress());
			vsConstantBuffers[i].next();
		}
		for (int i = 0; i < psConstantBuffers.size(); i++)
		{
			core->GetCommandList()->SetGraphicsRootConstantBufferView(1, psConstantBuffers[i].getGPUAddress());
			psConstantBuffers[i].next();
		}
	}
};