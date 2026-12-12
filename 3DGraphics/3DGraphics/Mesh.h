#pragma once
#include "Math.h"
#include "Core.h"
#include "Colour.h"

// Vertex structure for static meshes
struct STATIC_VERTEX
{
	Vector3 pos;
	Vector3 normal;
	Vector4 tangent;
	float tu;
	float tv;
};

// Vertex structure for animated meshes, uses skeletons for animations
struct ANIMATED_VERTEX
{
	Vector3 pos;
	Vector3 normal;
	Vector4 tangent;
	float tu;
	float tv;
	unsigned int bonesIDs[4];
	float boneWeights[4];
};

// Vertex structure for skyboxes
struct SKYBOX_VERTEX
{
	Vector3 pos;
	float tu;
	float tv;
};

// Structure for instances, need to store its own world position
struct INSTANCE
{
	Matrix w;
};

class VertexLayoutClass
{
public:
	ID3D12Resource* vertexBuffer;
	ID3D12Resource* indexBuffer;
	D3D12_VERTEX_BUFFER_VIEW vbView;
	D3D12_INDEX_BUFFER_VIEW ibView;
	D3D12_INPUT_LAYOUT_DESC inputLayoutDesc;
	unsigned int numMeshIndices;

	// Input layout for static meshes
	// Need normal and tangent for normal mapping
	static const D3D12_INPUT_LAYOUT_DESC& getStaticLayout()
	{
		static const D3D12_INPUT_ELEMENT_DESC inputLayoutStatic[] = {
		{ "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "NORMAL" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TANGENT" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0,
		D3D12_APPEND_ALIGNED_ELEMENT , D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TEXCOORD" , 0, DXGI_FORMAT_R32G32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		};
		static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutStatic , 4 };
		return desc;
	}

	// Input layout for instanced static meshes specifically
	// Same as getStaticLayout(), but there needs to be data for per-instance positions
	static const D3D12_INPUT_LAYOUT_DESC& getInstancedStaticLayout()
	{
		static const D3D12_INPUT_ELEMENT_DESC inputLayoutStaticInstanced[] = {
		{ "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "NORMAL" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TANGENT" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TEXCOORD" , 0, DXGI_FORMAT_R32G32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "WORLD" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 0, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
		{ "WORLD" , 1, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 16, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
		{ "WORLD" , 2, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 32, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
		{ "WORLD" , 3, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 48, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
		};
		static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutStaticInstanced , 8 };
		return desc;
	}

	// Input layout for animated meshes
	// Need data for the skeletal animation
	static const D3D12_INPUT_LAYOUT_DESC& getAnimatedLayout()
	{
		static const D3D12_INPUT_ELEMENT_DESC inputLayoutAnimated[] = {
		{ "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "NORMAL" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TANGENT" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TEXCOORD" , 0, DXGI_FORMAT_R32G32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "BONEIDS" , 0, DXGI_FORMAT_R32G32B32A32_UINT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "BONEWEIGHTS" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		};
		static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutAnimated , 6 };
		return desc;
	}

	// Input layout for skyboxes
	// Very simplistic as it only needs a position and texture
	static const D3D12_INPUT_LAYOUT_DESC& GetSkyboxLayout()
	{
		static const D3D12_INPUT_ELEMENT_DESC inputLayoutSkybox[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		{ "TEXCOORD" , 0, DXGI_FORMAT_R32G32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
		};
		static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutSkybox , 2};
		return desc;
	}

	// Different init functions for every type of mesh
	void init(Core* core, std::vector<STATIC_VERTEX> vertices, std::vector<unsigned int> indices)
	{
		inputLayoutDesc = getStaticLayout();

		Init(core, &vertices[0], sizeof(STATIC_VERTEX), vertices.size(), &indices[0], indices.size());
	}
	void init(Core* core, std::vector <ANIMATED_VERTEX> vertices, std::vector <unsigned int> indices)
	{
		inputLayoutDesc = getAnimatedLayout();
		Init(core, &vertices[0], sizeof(ANIMATED_VERTEX), vertices.size(), &indices[0], indices.size());
	}
	void init(Core* core, std::vector<SKYBOX_VERTEX> vertices, std::vector<unsigned int> indices)
	{
		inputLayoutDesc = GetSkyboxLayout();

		Init(core, &vertices[0], sizeof(SKYBOX_VERTEX), vertices.size(), &indices[0], indices.size());
	}
	void Init(Core* core, void* vertices, int vertexSizeInBytes, int numVertices, unsigned int* indices, int numIndices)
	{
		D3D12_HEAP_PROPERTIES heapprops = {};
		heapprops.Type = D3D12_HEAP_TYPE_DEFAULT;
		heapprops.CreationNodeMask = 1;
		heapprops.VisibleNodeMask = 1;

		D3D12_RESOURCE_DESC vbDesc = {};
		vbDesc.Width = numVertices * vertexSizeInBytes;
		vbDesc.Height = 1;
		vbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		vbDesc.DepthOrArraySize = 1;
		vbDesc.MipLevels = 1;
		vbDesc.SampleDesc.Count = 1;
		vbDesc.SampleDesc.Quality = 0;
		vbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &vbDesc,
			D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&vertexBuffer));

		core->uploadResource(vertexBuffer, vertices, numVertices * vertexSizeInBytes,
			D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

		vbView.BufferLocation = vertexBuffer->GetGPUVirtualAddress();
		vbView.StrideInBytes = vertexSizeInBytes;
		vbView.SizeInBytes = numVertices * vertexSizeInBytes;

		D3D12_RESOURCE_DESC ibDesc;
		memset(&ibDesc, 0, sizeof(D3D12_RESOURCE_DESC));
		ibDesc.Width = numIndices * sizeof(unsigned int);
		ibDesc.Height = 1;
		ibDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		ibDesc.DepthOrArraySize = 1;
		ibDesc.MipLevels = 1;
		ibDesc.SampleDesc.Count = 1;
		ibDesc.SampleDesc.Quality = 0;
		ibDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		HRESULT hr = core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &ibDesc,
			D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&indexBuffer));
		core->uploadResource(indexBuffer, indices, numIndices * sizeof(unsigned int),
			D3D12_RESOURCE_STATE_INDEX_BUFFER);

		ibView.BufferLocation = indexBuffer->GetGPUVirtualAddress();
		ibView.Format = DXGI_FORMAT_R32_UINT;
		ibView.SizeInBytes = numIndices * sizeof(unsigned int);
		numMeshIndices = numIndices;
	}

	void draw(Core* core)
	{
		core->GetCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core->GetCommandList()->IASetVertexBuffers(0, 1, &vbView);
		core->GetCommandList()->IASetIndexBuffer(&ibView);
		core->GetCommandList()->DrawIndexedInstanced(numMeshIndices, 1, 0, 0, 0);
	}

	// Draw the mesh with instancing
	void drawInstanced(Core* core, D3D12_VERTEX_BUFFER_VIEW* instanceView, unsigned int numInstances)
	{
		D3D12_VERTEX_BUFFER_VIEW bufferViews[2];
		bufferViews[0] = vbView;
		bufferViews[1] = *instanceView;
		core->GetCommandList()->IASetVertexBuffers(0, 2, bufferViews);
		core->GetCommandList()->IASetIndexBuffer(&ibView);
		core->GetCommandList()->DrawIndexedInstanced(numMeshIndices, numInstances, 0, 0, 0);
	}

	// Used for the skybox
	// Draws a single face of a plane, given the index only needs to be 6
	void drawFace(Core* core, int faceIndex)
	{
		core->GetCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core->GetCommandList()->IASetVertexBuffers(0, 1, &vbView);
		core->GetCommandList()->IASetIndexBuffer(&ibView);
		core->GetCommandList()->DrawIndexedInstanced(6, 1, faceIndex * 6, 0, 0);
	}
};