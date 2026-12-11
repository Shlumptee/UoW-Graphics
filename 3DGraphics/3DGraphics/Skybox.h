#pragma once
#include "Mesh.h"
#include "GEMLoader.h"
#include "Texture.h"
#include "ShaderManager.h"
#include "PSOManager.h"
#include "Camera.h"
#include <iostream>
#include <sstream>
#include <fstream>

class SkyboxMesh
{
public:
	std::vector <VertexLayoutClass*> meshes;
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;
	PSOManager psos;
	ConstantBuffer constantBuffer;

	std::vector<ConstantBuffer> vsConstantBuffers;
	std::vector<ConstantBuffer> psConstantBuffers;

	Matrix planeWorld;

	std::map<std::string, int> textureBindPoints;
	std::vector<std::string> textureFilenames;

	VertexLayoutClass mesh;
	std::vector<SKYBOX_VERTEX> vertices;
	std::vector<unsigned int> indices;

	TextureManager* textures;

	void CreateCube()
	{
		vertices.clear();
		indices.clear();

		// Front face
		vertices.push_back({ Vector3(-1, -1, -1) });
		vertices.push_back({ Vector3(-1,  1, -1) });
		vertices.push_back({ Vector3(1,  1, -1) });
		vertices.push_back({ Vector3(1, -1, -1) });

		// Back face
		vertices.push_back({ Vector3(1, -1, 1) });
		vertices.push_back({ Vector3(1,  1, 1) });
		vertices.push_back({ Vector3(-1,  1, 1) });
		vertices.push_back({ Vector3(-1, -1, 1) });

		// Left face
		vertices.push_back({ Vector3(-1, -1,  1) });
		vertices.push_back({ Vector3(-1,  1,  1) });
		vertices.push_back({ Vector3(-1,  1, -1) });
		vertices.push_back({ Vector3(-1, -1, -1) });

		// Right face
		vertices.push_back({ Vector3(1, -1, -1) });
		vertices.push_back({ Vector3(1,  1, -1) });
		vertices.push_back({ Vector3(1,  1,  1) });
		vertices.push_back({ Vector3(1, -1,  1) });

		// Top face
		vertices.push_back({ Vector3(-1, 1, -1) });
		vertices.push_back({ Vector3(-1, 1,  1) });
		vertices.push_back({ Vector3(1, 1,  1) });
		vertices.push_back({ Vector3(1, 1, -1) });

		// Bottom face
		vertices.push_back({ Vector3(-1, -1,  1) });
		vertices.push_back({ Vector3(-1, -1, -1) });
		vertices.push_back({ Vector3(1, -1, -1) });
		vertices.push_back({ Vector3(1, -1,  1) });

		// Generate indices for each face
		for (int i = 0; i < 6; i++)
		{
			unsigned int start = i * 4;

			indices.push_back(start);
			indices.push_back(start + 1);
			indices.push_back(start + 2);

			indices.push_back(start);
			indices.push_back(start + 2);
			indices.push_back(start + 3);
		}
	}

	void Init(Core* core, std::string filename, TextureManager* _textures)
	{
		textures = _textures;

		planeWorld.Identity();
		GEMLoader::GEMModelLoader loader;
		std::vector <GEMLoader::GEMMesh> gemmeshes;
		loader.load(filename, gemmeshes);
		for (int i = 0; i < gemmeshes.size(); i++)
		{
			VertexLayoutClass* mesh = new VertexLayoutClass();
			std::vector<STATIC_VERTEX> vertices;
			for (int j = 0; j < gemmeshes[i].verticesStatic.size(); j++)
			{
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
				vertices.push_back(v);
			}
			// For now putting the animated vertices in the same buffer as static vertices, but this will need to be changed soon
			for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); j++)
			{
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(STATIC_VERTEX));
				vertices.push_back(v);
			}
			textureFilenames.push_back("./Assets/" + gemmeshes[i].material.find("albedo").getValue());
			textures->Load(core, "./Assets/" + gemmeshes[i].material.find("albedo").getValue());
			// Load texture with filename: gemmeshes [ i ]. material.find ("albedo"). getValue ()
			mesh->init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}

		SetScale(Vector3(10.0f, 10.0f, 10.0f));
	}

	std::string ReadShader(std::string filename)
	{
		std::ifstream file(filename);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	void Compile(Core* core, std::string vertexShaderStr, std::string pixelShaderStr, std::string filename, TextureManager* _textures, ShaderManager* _shaders)
	{
		vertexShader = _shaders->Load(core, vertexShaderStr, "VS", "vs_5_0");
		pixelShader = _shaders->Load(core, pixelShaderStr, "PS", "ps_5_0");

		ReflectShader(core, vertexShader, vsConstantBuffers);
		ReflectShader(core, pixelShader, psConstantBuffers);

		Init(core, filename, _textures);
		psos.createPSO(core, "Skybox", vertexShader, pixelShader, meshes[0]->inputLayoutDesc);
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

		for (int i = 0; i < desc.BoundResources; i++)
		{
			D3D12_SHADER_INPUT_BIND_DESC bindDesc;
			reflection->GetResourceBindingDesc(i, &bindDesc);
			if (bindDesc.Type == D3D_SIT_TEXTURE)
			{
				textureBindPoints.insert({ bindDesc.Name , bindDesc.BindPoint });
			}
		}
	}

	void draw(Core* core, Camera& camera, TextureManager* textures)
	{
		planeWorld.Identity();
		SetPosition(Vector3(camera.position.x, camera.position.y - 50.0f, camera.position.z));
		SetScale(Vector3(100.0f, 100.0f, 100.0f));

		core->beginRenderPass();

		for (int i = 0; i < vsConstantBuffers.size(); i++)
		{
			vsConstantBuffers[i].update("W", &planeWorld);
			vsConstantBuffers[i].update("VP", &camera.viewProjection);
		}

		apply(core);
		psos.bind(core, "Skybox");

		for (int i = 0; i < meshes.size(); i++)
		{
			updateTexturePS(core, "tex", 2, textures->Find(textureFilenames[i]));
			meshes[i]->draw(core);
		}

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

	void updateTexturePS(Core* core, std::string name, int RootIndex, int heapOffset)
	{
		UINT bindPoint = textureBindPoints[name];
		D3D12_GPU_DESCRIPTOR_HANDLE handle = core->srvHeap.gpuHandle;
		handle.ptr = handle.ptr + (UINT64)(heapOffset - bindPoint) * (UINT64)core->srvHeap.incrementSize;
		core->GetCommandList()->SetGraphicsRootDescriptorTable(RootIndex, handle);
	}

	void SetScale(Vector3 scale)
	{
		planeWorld.Scale(scale);
	}
	void SetPosition(Vector3 position)
	{
		planeWorld.Translate(position);
	}
	void SetRotation(Vector3 rotation)
	{
		planeWorld.RotateX(rotation.x);
		planeWorld.RotateY(rotation.y);
		planeWorld.RotateZ(rotation.z);
	}
};