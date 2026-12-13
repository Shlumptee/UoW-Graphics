#pragma once

#include "Mesh.h"
#include "GEMLoader.h"
#include "Texture.h"
#include "ShaderManager.h"
#include <iostream>
#include <sstream>
#include <fstream>

class StaticMesh
{
public:
	std::vector <VertexLayoutClass *> meshes;
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;
	ID3DBlob* vertexShaderInstanced = nullptr;
	PSOManager psos;
	ConstantBuffer constantBuffer;

	std::vector<ConstantBuffer> vsConstantBuffers;
	std::vector<ConstantBuffer> psConstantBuffers;
	std::vector<ConstantBuffer> vsConstantBuffersInstanced;

	Matrix planeWorld;

	std::map<std::string, int> textureBindPoints;
	std::vector <std::string> textureFilenames;

	TextureManager* textures;

	ID3D12Resource* instanceBuffer = nullptr;
	D3D12_VERTEX_BUFFER_VIEW instanceView = {};
	std::vector<INSTANCE> instances;
	unsigned int instanceCount = 0;

	float time = 0.0f;

	StaticMesh()
	{
	}

	// Init mesh from a .GEM file
	void Init(Core* core, std::string filename, TextureManager* _textures)
	{
		textures = _textures;

		planeWorld.Identity();
		GEMLoader::GEMModelLoader loader;
		std::vector <GEMLoader::GEMMesh> gemmeshes;
		loader.load(filename, gemmeshes);

		// Loop through the meshcount found in the .gem file and create a new VertexLayoutClass for each mesh
		for (int i = 0; i < gemmeshes.size(); i++)
		{
			VertexLayoutClass* mesh = new VertexLayoutClass();
			std::vector<STATIC_VERTEX> vertices;

			// Copy the vertices from the gemmesh into a new vector of STATIC_VERTEX
			for (int j = 0; j < gemmeshes[i].verticesStatic.size(); j++)
			{
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
				vertices.push_back(v);
			}
			// For now putting the animated vertices in the same buffer as static vertices, but this will need to be changed soon
			/*for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); j++)
			{
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(STATIC_VERTEX));
				vertices.push_back(v);
			}*/
			// Load the albedo, read from the file
			// Texture needs to be the same string of text found in the file, does not include the same filepath as this project so ./Assets/ needs to be added to the front of the string
			textureFilenames.push_back("./Assets/" + gemmeshes[i].material.find("albedo").getValue());
			textures->Load(core, "./Assets/" + gemmeshes[i].material.find("albedo").getValue());
			// Load the normal map
			textureFilenames.push_back("./Assets/" + gemmeshes[i].material.find("nh").getValue());
			textures->Load(core, "./Assets/" + gemmeshes[i].material.find("nh").getValue());
			// Load texture with filename: gemmeshes [ i ]. material.find ("albedo"). getValue ()
			// Create vertex + index buffers for the mesh
			mesh->init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}
	}

	// Init instanced mesh with a vector of instances
	void Init(Core* core, std::vector<INSTANCE>& newInstances)
	{
		// Set the instance buffer with the new instances
		instanceCount = newInstances.size();
		instances.resize(instanceCount);
		for (int i = 0; i < instanceCount; i++)
		{
			instances[i].w = newInstances[i].w;
		}
		unsigned int bufferSize = instanceCount * sizeof(INSTANCE);

		// Create the instance buffer
		D3D12_HEAP_PROPERTIES heapprops = {};
		heapprops.Type = D3D12_HEAP_TYPE_DEFAULT;
		heapprops.CreationNodeMask = 1;
		heapprops.VisibleNodeMask = 1;

		D3D12_RESOURCE_DESC vbDesc = {};
		vbDesc.Width = bufferSize;
		vbDesc.Height = 1;
		vbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		vbDesc.DepthOrArraySize = 1;
		vbDesc.MipLevels = 1;
		vbDesc.SampleDesc.Count = 1;
		vbDesc.SampleDesc.Quality = 0;
		vbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		// Upload to GPU
		core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &vbDesc, D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&instanceBuffer));
		core->uploadResource(instanceBuffer, instances.data(), bufferSize, D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

		// Set the instance buffer view
		instanceView.BufferLocation = instanceBuffer->GetGPUVirtualAddress();
		instanceView.StrideInBytes = sizeof(INSTANCE);
		instanceView.SizeInBytes = bufferSize;
	}

	// Read a shader file and return the contents as a string
	std::string ReadShader(std::string filename)
	{
		std::ifstream file(filename);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	void Update(float dt)
	{
		time += dt;
	}


	void Compile(Core* core, std::string vertexShaderStr, std::string pixelShaderStr, std::string filename, TextureManager* _textures, ShaderManager* _shaders)
	{
		vertexShader = _shaders->Load(core, vertexShaderStr, "VS", "vs_5_0");
		pixelShader = _shaders->Load(core, pixelShaderStr, "PS", "ps_5_0");

		// Reflect the shaders to get constant buffer information
		ReflectShader(core, vertexShader, vsConstantBuffers);
		ReflectShader(core, pixelShader, psConstantBuffers);

		// Load the model after creating shaders and create pipeline state using the correct descriptor
		Init(core, filename, _textures);
		psos.createPSO(core, "StaticMesh", vertexShader, pixelShader, meshes[0]->inputLayoutDesc);
	}

	// Instanced shader compilation
	void CompileInstanced(Core* core, std::string vertexShaderStr, ShaderManager* _shaders, std::vector<INSTANCE>& newInstances)
	{
		vertexShaderInstanced = _shaders->Load(core, vertexShaderStr, "VS", "vs_5_0");

		// Reflect the shaders to get constant buffer information
		ReflectShader(core, vertexShaderInstanced, vsConstantBuffersInstanced);

		// Load the model after creating shaders and create pipeline state using a specific descriptor for instanced rendering
		Init(core, newInstances);
		psos.createPSO(core, "StaticMeshInstanced", vertexShaderInstanced, pixelShader, VertexLayoutClass::getInstancedStaticLayout());
	}

	void ReflectShader(Core* core, ID3DBlob* shader, std::vector<ConstantBuffer>& constantBuffers)
	{
		ID3D12ShaderReflection* reflection = nullptr;
		D3DReflect(shader->GetBufferPointer(), shader->GetBufferSize(), IID_PPV_ARGS(&reflection));
		D3D12_SHADER_DESC desc;
		reflection->GetDesc(&desc);

		// Find every constant buffer listed in the shader
		for (int i = 0; i < desc.ConstantBuffers; i++)
		{
			ConstantBuffer buffer;
			ID3D12ShaderReflectionConstantBuffer* constantBuffer = reflection->GetConstantBufferByIndex(i);
			D3D12_SHADER_BUFFER_DESC cbDesc;
			constantBuffer->GetDesc(&cbDesc);
			buffer.name = cbDesc.Name;
			buffer.init(core, cbDesc.Size);
			unsigned int totalSize = 0;

			// Record the variable names, offsets, and sizes for each constant buffer variable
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

		// Record the register each shader is using for every texture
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

	void draw(Core* core, Matrix* VP, TextureManager* textures)
	{
		core->beginRenderPass();

		// Update constant buffer variables
		for (int i = 0; i < vsConstantBuffers.size(); i++)
		{
			vsConstantBuffers[i].update("W", &planeWorld);
			vsConstantBuffers[i].update("VP", VP);
			vsConstantBuffers[i].update("t", &time);
		}

		apply(core);
		psos.bind(core, "StaticMesh");

		// Loop through meshes and draw each one
		for (int i = 0; i < meshes.size(); i++)
		{
			updateTexturePS(core, "tex", 2, textures->Find(textureFilenames[i * 2]));
			updateTexturePS(core, "normalMap", 3, textures->Find(textureFilenames[i * 2 + 1]));
			meshes[i]->draw(core);
		}

	}

	// Draw function for instanced rendering
	void drawInstanced(Core* core, Matrix* VP)
	{
		core->beginRenderPass();

		// Update instance constant buffer with VP matrix and time
		for (int i = 0; i < vsConstantBuffersInstanced.size(); i++)
		{
			vsConstantBuffersInstanced[i].update("VP", VP);
			vsConstantBuffersInstanced[i].update("t", &time);
		}

		applyInstanced(core);
		psos.bind(core, "StaticMeshInstanced");

		// Loop through meshes and draw each one with instancing
		for (int i = 0; i < meshes.size(); i++)
		{
			updateTexturePS(core, "tex", 2, textures->Find(textureFilenames[i * 2]));
			updateTexturePS(core, "normalMap", 3, textures->Find(textureFilenames[i * 2 + 1]));
			meshes[i]->drawInstanced(core, &instanceView, instanceCount);
		}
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

	private:
		// Binds vertex and pixel shader constant buffers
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

		// Binds constant buffers for instanced shaders specifically
		void applyInstanced(Core* core)
		{
			for (int i = 0; i < vsConstantBuffersInstanced.size(); i++)
			{
				core->GetCommandList()->SetGraphicsRootConstantBufferView(0, vsConstantBuffersInstanced[i].getGPUAddress());
				vsConstantBuffersInstanced[i].next();
			}
			for (int i = 0; i < psConstantBuffers.size(); i++)
			{
				core->GetCommandList()->SetGraphicsRootConstantBufferView(1, psConstantBuffers[i].getGPUAddress());
				psConstantBuffers[i].next();
			}
		}

		// Binds a texture using the register and descriptor heap offset
		void updateTexturePS(Core* core, std::string name, int RootIndex, int heapOffset)
		{
			UINT bindPoint = textureBindPoints[name];
			D3D12_GPU_DESCRIPTOR_HANDLE handle = core->srvHeap.gpuHandle;
			handle.ptr = handle.ptr + (UINT64)(heapOffset - bindPoint) * (UINT64)core->srvHeap.incrementSize;
			core->GetCommandList()->SetGraphicsRootDescriptorTable(RootIndex, handle);
		}
};