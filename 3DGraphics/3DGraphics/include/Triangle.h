#pragma once

#include "Math.h"
#include "Colour.h"
#include "Core.h"

#include <cmath>
#include <iostream>

//class Triangle
//{
//public:
//	union
//	{
//		Vector4 v[3];
//		struct
//		{
//			Vector4 v0, v1, v2;
//		};
//	};
//	float width, height;
//
//	Triangle()
//	{
//
//	}
//	Triangle(Vector4 _v0, Vector4 _v1, Vector4 _v2, GamesEngineeringBase::Window& window)
//	{
//		v0 = _v0;
//		v1 = _v1;
//		v2 = _v2;
//
//		width = window.getWidth();
//		height = window.getHeight();
//	}
//	Triangle(float _x, float _y, float _width, float _height)
//	{
//		width = _width;
//		height = _height;
//		float halfHeight = _height / 2;
//		float halfWidth = _width / 2;
//
//		v0 = { 0, height, 0.0f, 1.0f };
//		v1 = { halfWidth, 0.0f, 0.0f, 1.0f };
//		v2 = { width, height, 0.0f, 1.0f };
//	}
//	Triangle(float _width, float _height)
//	{
//		width = _width;
//		height = _height;
//		float halfHeight = _height / 2;
//		float halfWidth = _width / 2;
//
//		v0 = { 0, height, 0.0f, 1.0f };
//		v1 = { halfWidth, 0.0f, 0.0f, 1.0f };
//		v2 = { width, height, 0.0f, 1.0f };
//	}
//
//	float Edge(const Vector4& v0, const Vector4& v1, const Vector4& p)
//	{
//		return (((p.x - v0.x) * (v1.y - v0.y)) - ((v1.x - v0.x) * (p.y - v0.y)));
//	}
//
//	void FindBounds(const Vector4& v0, const Vector4& v1, const Vector4& v2, Vector4& tr, Vector4& bl)
//	{
//		// MAKE CALC FUNC FOR WIDTH / HEIGHT??
//		tr.x = std::min(std::max(std::max(v0.x, v1.x), v2.x), width - 1);
//		tr.y = std::min(std::max(std::max(v0.y, v1.y), v2.y), height - 1);
//		bl.x = std::max(std::min(std::min(v0.x, v1.x), v2.x), 0.0f);
//		bl.y = std::max(std::min(std::min(v0.y, v1.y), v2.y), 0.0f);
//	}
//
//	void CalculateBarycentrics(Vector4& p)
//	{
//		float alpha = Edge(v[1], v[2], p);
//		float beta = Edge(v[2], v[0], p);
//		float gamma = Edge(v[0], v[1], p);
//	}
//
//	void Draw(GamesEngineeringBase::Window& canvas, Matrix& projection, Matrix& view, std::vector<float>& depthBuffer)
//	{
//		Vector4 projected[3];
//		for (int i = 0; i < 3; i++)
//		{
//			Vector4 viewVert = view.Mul(v[i]);
//
//			projected[i] = projection.ToScreen(viewVert, canvas.getWidth(), canvas.getHeight());
//		}
//
//		float projArea = Edge(projected[0], projected[1], projected[2]);
//		float area = 1.0f / projArea;
//		Vector4 tr, bl;
//		FindBounds(projected[0], projected[1], projected[2], tr, bl);
//		for (int y = (int)bl.y; y < (int)tr.y + 1; y++)
//		{
//			for (int x = (int)bl.x; x < (int)tr.x + 1; x++)
//			{
//				Vector4 p(x + 0.5f, y + 0.5f, 0.0f, 1.0f);
//				float alpha = Edge(projected[1], projected[2], p);
//				float beta = Edge(projected[2], projected[0], p);
//				float gamma = Edge(projected[0], projected[1], p);
//
//				alpha *= area;
//				beta *= area;
//				gamma *= area;
//
//				if (alpha >= 0 && beta >= 0 && gamma >= 0)
//				{
//					float depth = (alpha * projected[0].z) + (beta * projected[1].z) + (gamma * projected[2].z);
//					int index = x + (y * canvas.getWidth());
//
//					if (depth < depthBuffer[index])
//					{
//						depthBuffer[index] = depth;
//
//						//Colour frag = SimpleInterpolateAttribute(Colour(1.0f, 0.0f, 0.0f), Colour(0.0f, 1.0f, 0.0f), Colour(0.0f, 0.0f, 1.0f), alpha, beta, gamma);
//						float frag_w = (alpha * projected[0].w) + (beta * projected[1].w) + (gamma * projected[2].w);
//						Colour frag = PerspectiveCorrectInterpolationAttribute(Colour(1.0f, 0.0f, 0.0f), Colour(0.0f, 1.0f, 0.0f), Colour(0.0f, 0.0f, 1.0f), projected[0].w, projected[1].w, projected[2].w, alpha, beta, gamma, frag_w);
//						canvas.draw(x, y, frag.r * 255, frag.g * 255, frag.b * 255);
//					}
//				}
//			}
//		}
//	}
//
//	template <typename T>
//	T SimpleInterpolateAttribute(T a0, T a1, T a2, float alpha, float beta, float gamma)
//	{
//		return (a0 * alpha) + (a1 * beta) + (a2 * gamma);
//	}
//
//	template <typename T>
//	T PerspectiveCorrectInterpolationAttribute(T a0, T a1, T a2, float v0_w, float v1_w, float v2_w, float alpha, float beta, float gamma, float frag_w)
//	{
//		T attribute[3];
//		attribute[0] = a0 * alpha * v0_w;
//		attribute[1] = a1 * beta * v1_w;
//		attribute[2] = a2 * gamma * v2_w;
//		
//		return ((attribute[0] + attribute[1] + attribute[2]) / frag_w);
//	}
//};

struct PRIM_VERTEX
{
	Vector3 position;
	Colour colour;
};

class ScreenSpaceTriangle
{
public:
	ID3D12Resource* vertexBuffer;
	D3D12_VERTEX_BUFFER_VIEW vbView;

	D3D12_INPUT_ELEMENT_DESC inputLayout[2];
	D3D12_INPUT_LAYOUT_DESC inputLayoutDesc;

	void Init(Core* core)
	{
		PRIM_VERTEX vertices[3];
		vertices[0].position = Vector3(0, 1.0f, 0);
		vertices[0].colour = Colour(0, 1.0f, 0);
		vertices[1].position = Vector3(-1.0f, -1.0f, 0);
		vertices[1].colour = Colour(1.0f, 0, 0);
		vertices[2].position = Vector3(1.0f, -1.0f, 0);
		vertices[2].colour = Colour(0, 0, 1.0f);

		Init(core, &vertices[0], sizeof(PRIM_VERTEX), 3);

		inputLayout[0] = { "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 };
		inputLayout[1] = { "COLOUR" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 };
		inputLayoutDesc.NumElements = 2;
		inputLayoutDesc.pInputElementDescs = inputLayout;
	}

	void Init(Core* core, void* vertices, int vertexSizeInBytes, int numVertices)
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
	}

	void draw(Core* core)
	{
		core->GetCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core->GetCommandList()->IASetVertexBuffers(0, 1, &vbView);
		core->GetCommandList()->DrawInstanced(3, 1, 0, 0);
	}
};