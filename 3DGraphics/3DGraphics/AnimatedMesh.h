#pragma once

#include "Mesh.h"
#include "GEMLoader.h"
#include "Texture.h"
#include "ShaderManager.h"
#include "animation.h"
#include "PSOManager.h"

#include <iostream>
#include <sstream>
#include <fstream>

class AnimatedMesh
{
public:
	std::vector <VertexLayoutClass*> meshes;
	Animation animation;
	AnimationInstance instance;
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;
	PSOManager psos;
	ConstantBuffer constantBuffer;

	std::vector<ConstantBuffer> vsConstantBuffers;
	std::vector<ConstantBuffer> psConstantBuffers;

	Matrix planeWorld;

	std::map<std::string, int> textureBindPoints;
	std::vector <std::string> textureFilenames;

	TextureManager* textures;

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
	AnimatedMesh()
	{
	}

	void Init(Core* core, std::string filename, TextureManager* _textures)
	{
		textures = _textures;

		planeWorld.Identity();
		GEMLoader::GEMModelLoader loader;
		std::vector <GEMLoader::GEMMesh> gemmeshes;
		GEMLoader::GEMAnimation gemanimation;
		loader.load(filename, gemmeshes, gemanimation);
		for (int i = 0; i < gemmeshes.size(); i++)
		{
			VertexLayoutClass* mesh = new VertexLayoutClass();
			std::vector<ANIMATED_VERTEX> vertices;
			for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); j++)
			{
				ANIMATED_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(ANIMATED_VERTEX));
				vertices.push_back(v);
			}
			textureFilenames.push_back("./Assets/" + gemmeshes[i].material.find("albedo").getValue());
			textures->Load(core, "./Assets/" + gemmeshes[i].material.find("albedo").getValue());
			textureFilenames.push_back("./Assets/" + gemmeshes[i].material.find("nh").getValue());
			textures->Load(core, "./Assets/" + gemmeshes[i].material.find("nh").getValue());
			// Load texture with filename: gemmeshes [ i ]. material.find ("albedo"). getValue ()
			mesh->init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}

		for (int i = 0; i < gemanimation.bones.size(); i++)
		{
			Bone bone;
			bone.name = gemanimation.bones[i].name;
			memcpy(&bone.offset, &gemanimation.bones[i].offset, 16 * sizeof(float));
			bone.parentIndex = gemanimation.bones[i].parentIndex;
			animation.skeleton.bones.push_back(bone);
		}

		for (int i = 0; i < gemanimation.animations.size(); i++)
		{
			std::string name = gemanimation.animations[i].name;
			AnimationSequence aseq;
			aseq.ticksPerSecond = gemanimation.animations[i].ticksPerSecond;
			for (int n = 0; n < gemanimation.animations[i].frames.size(); n++)
			{
				AnimationFrame frame;
				for (int index = 0; index < gemanimation.animations[i].frames[n].positions.size(); index++)
				{
					Vector3 p;
					Quaternion q;
					Vector3 s;
					memcpy(&p, &gemanimation.animations[i].frames[n].positions[index], sizeof(Vector3));
					frame.positions.push_back(p);
					memcpy(&q, &gemanimation.animations[i].frames[n].rotations[index], sizeof(Quaternion));
					frame.rotations.push_back(q);
					memcpy(&s, &gemanimation.animations[i].frames[n].scales[index], sizeof(Vector3));
					frame.scales.push_back(s);
				}
				aseq.frames.push_back(frame);
			}
			animation.animations.insert({ name, aseq });
		}

		instance.Init(&animation, "Run");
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
		psos.createPSO(core, "AnimatedMesh", vertexShader, pixelShader, meshes[0]->inputLayoutDesc);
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

	void Update(float dt, std::string name)
	{
		instance.update(name, dt);
	}

	void draw(Core* core, Matrix* VP, TextureManager* textures)
	{
		core->beginRenderPass();

		for (int i = 0; i < vsConstantBuffers.size(); i++)
		{
			vsConstantBuffers[i].update("W", &planeWorld);
			vsConstantBuffers[i].update("VP", VP);
			vsConstantBuffers[i].update("bones", instance.matrices);
		}

		apply(core);
		std::string name = "AnimatedMesh";
		psos.bind(core, name.c_str());

		for (int i = 0; i < meshes.size(); i++)
		{
			updateTexturePS(core, "tex", 2, textures->Find(textureFilenames[i]));
			updateTexturePS(core, "normalMap", 3, textures->Find(textureFilenames[i + 1]));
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