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

	// Taken from a previous project made in OpenGL, used a similar function to create a cube but this one needed UV coords per vertex
	// The UVs were a pain to figure out
	void CreateCube()
	{
		// Front face
		vertices.push_back({ Vector3(-1, -1, -1), 0.0f, 1.0f });
		vertices.push_back({ Vector3(-1,  1, -1), 0.0f, 0.0f });
		vertices.push_back({ Vector3(1,  1, -1), 1.0f, 0.0f });
		vertices.push_back({ Vector3(1, -1, -1), 1.0f, 1.0f });

		// Back face
		vertices.push_back({ Vector3(1, -1, 1), 0.0f, 1.0f });
		vertices.push_back({ Vector3(1,  1, 1), 0.0f, 0.0f });
		vertices.push_back({ Vector3(-1,  1, 1), 1.0f, 0.0f });
		vertices.push_back({ Vector3(-1, -1, 1), 1.0f, 1.0f });

		// Left face
		vertices.push_back({ Vector3(-1, -1,  1), 0.0f, 1.0f });
		vertices.push_back({ Vector3(-1,  1,  1), 0.0f, 0.0f });
		vertices.push_back({ Vector3(-1,  1, -1), 1.0f, 0.0f });
		vertices.push_back({ Vector3(-1, -1, -1), 1.0f, 1.0f });

		// Right face
		vertices.push_back({ Vector3(1, -1, -1), 0.0f, 1.0f });
		vertices.push_back({ Vector3(1,  1, -1), 0.0f, 0.0f });
		vertices.push_back({ Vector3(1,  1,  1), 1.0f, 0.0f });
		vertices.push_back({ Vector3(1, -1,  1), 1.0f, 1.0f });

		// Top face
		vertices.push_back({ Vector3(-1, 1, -1), 0.0f, 0.0f });
		vertices.push_back({ Vector3(-1, 1,  1), 0.0f, 1.0f });
		vertices.push_back({ Vector3(1, 1,  1), 1.0f, 0.0f });
		vertices.push_back({ Vector3(1, 1, -1), 1.0f, 1.0f });

		// Bottom face
		vertices.push_back({ Vector3(-1, -1,  1), 0.0f, 1.0f });
		vertices.push_back({ Vector3(-1, -1, -1), 0.0f, 0.0f });
		vertices.push_back({ Vector3(1, -1, -1), 1.0f, 0.0f });
		vertices.push_back({ Vector3(1, -1,  1), 1.0f, 1.0f });

		// Generate indices for each face of the cube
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

	// Initialise the skybox with 6 textures, one for each face of the cube
	void Init(Core* core, std::string filename[6], TextureManager* _textures)
	{
		textures = _textures;

		// Set the world matrix to identity
		planeWorld.Identity();

		// Load all 6 faces seperately and store into the texture manager as well as in a vector for drawing
		for (int i = 0; i < 6; i++)
		{
			textureFilenames.push_back(filename[i]);
			textures->Load(core, filename[i]);
		}

		// Create the cube mesh, I think it's faster creating it this way than loading a model (UNTESTED)
		CreateCube();

		mesh.init(core, vertices, indices);

		SetScale(Vector3(100.0f, 100.0f, 100.0f));
	}

	// Read a shader file and return the contents as a string
	std::string ReadShader(std::string filename)
	{
		std::ifstream file(filename);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	void Compile(Core* core, std::string vertexShaderStr, std::string pixelShaderStr, std::string filename[6], TextureManager* _textures, ShaderManager* _shaders)
	{
		vertexShader = _shaders->Load(core, vertexShaderStr, "VS", "vs_5_0");
		pixelShader = _shaders->Load(core, pixelShaderStr, "PS", "ps_5_0");

		// Reflect the shaders to get constant buffer information
		ReflectShader(core, vertexShader, vsConstantBuffers);
		ReflectShader(core, pixelShader, psConstantBuffers);

		// Load the model after creating shaders and create pipeline state using the correct descriptor
		Init(core, filename, _textures);
		psos.createPSO(core, "Skybox", vertexShader, pixelShader, mesh.inputLayoutDesc);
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

		// Record the variable names, offsets, and sizes for each constant buffer variable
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
		// Update position of the skybox to the position of the camera, so the player can never move past the skybox
		planeWorld.Identity();
		SetPosition(camera.position);
		SetScale(Vector3(100.0f, 100.0f, 100.0f));

		core->beginRenderPass();

		// Update constant buffer variables
		for (int i = 0; i < vsConstantBuffers.size(); i++)
		{
			vsConstantBuffers[i].update("W", &planeWorld);
			vsConstantBuffers[i].update("VP", &camera.viewProjection);
		}

		apply(core);
		psos.bind(core, "Skybox");

		// Loop through all sides of the cube and get the relevant texture
		for (int i = 0; i < 6; i++)
		{
			updateTexturePS(core, "tex", 2, textures->Find(textureFilenames[i]));
			mesh.drawFace(core, i);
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

		// Binds a texture using the register and descriptor heap offset
		void updateTexturePS(Core* core, std::string name, int RootIndex, int heapOffset)
		{
			UINT bindPoint = textureBindPoints[name];
			D3D12_GPU_DESCRIPTOR_HANDLE handle = core->srvHeap.gpuHandle;
			handle.ptr = handle.ptr + (UINT64)(heapOffset - bindPoint) * (UINT64)core->srvHeap.incrementSize;
			core->GetCommandList()->SetGraphicsRootDescriptorTable(RootIndex, handle);
		}
};