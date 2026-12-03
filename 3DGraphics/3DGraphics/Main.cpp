#define _USE_MATH_DEFINES

#include "Window.h"
#include "Math.h"
#include "Colour.h"
#include "Core.h"
#include "PSOManager.h"
#include "Triangle.h"
#include "GamesEngineeringBase.h"
#include "Plane.h"
#include "Cube.h"
#include "Sphere.h"
#include "StaticMesh.h"
#include "Texture.h"

#include <cmath>
#include <sstream>
#include <fstream>

struct alignas (16) ConstantBuffer1
{
	float time;
};

struct alignas (16) ConstantBuffer2
{
	float time;
	float padding[3];
	Vector4 lights[4];
};


//class Shader
//{
//public:
//	ID3DBlob* vertexShader;
//	ID3DBlob* pixelShader;
//	PSOManager psos;
//	ScreenSpaceTriangle prim;
//	ConstantBuffer constantBuffer;
//
//	Shader(Core* core)
//	{
//		constantBuffer.init(core, sizeof(ConstantBuffer2), 2);
//	}
//
//	std::string ReadShader(std::string filename)
//	{
//		std::ifstream file(filename);
//		std::stringstream buffer;
//		buffer << file.rdbuf();
//		return buffer.str();
//	}
//
//	void Compile(Core* core, std::string vertexShaderStr, std::string pixelShaderStr)
//	{
//		ID3DBlob* status;
//		HRESULT hr = D3DCompile(vertexShaderStr.c_str(), strlen(vertexShaderStr.c_str()), NULL,
//			NULL, NULL, "VS", "vs_5_0", 0, 0, &vertexShader, &status);
//
//		if (FAILED(hr))
//		{
//			MessageBoxA(NULL, (char*)status->GetBufferPointer(), "Vertex compilation failed", 0);
//			exit(0);
//		}
//
//		hr = D3DCompile(pixelShaderStr.c_str(), strlen(pixelShaderStr.c_str()), NULL, NULL,
//			NULL, "PS", "ps_5_0", 0, 0, &pixelShader, &status);
//
//		if (FAILED(hr))
//		{
//			MessageBoxA(NULL, (char*)status->GetBufferPointer(), "Pixel compilation failed", 0);
//			exit(0);
//		}
//
//		prim.Init(core);
//		psos.createPSO(core, "Triangle", vertexShader, pixelShader, prim.inputLayoutDesc);
//	}
//
//	void draw(Core* core, ConstantBuffer2* cb)
//	{
//		core->beginRenderPass();
//		//constantBuffer.update(cb, sizeof(ConstantBuffer2), core->frameIndex());
//		//core->GetCommandList()->SetGraphicsRootConstantBufferView(1, constantBuffer.getGPUAddress(core->frameIndex()));
//		psos.bind(core, "Triangle");
//		prim.draw(core);
//	}
//};


int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow)
{
	int WIDTH = 1024;
	int HEIGHT = 768;
	float dt = 0.0f;
	Window window;
	window.Create(WIDTH, HEIGHT, "Window");
	Core core;
	core.Init(window.hwnd, WIDTH, HEIGHT);
	//Shader shader(&core);
	//shader.Compile(&core, shader.ReadShader("./Vertex.txt"), shader.ReadShader("./Fragment.txt"));

	Matrix projection((float)WIDTH / (float)HEIGHT, 45.0f * (M_PI / 180.0f), 0.001f, 10000.0f);

	Vector3 from(0.0f, 0.0f, 0.0f);
	Vector3 to(0.0f, 0.0f, 0.0f);
	Vector3 up(0.0f, 1.0f, 0.0f);
	Matrix view(from, to, up);

	TextureManager textureManager;
	//textureManager.Load(&core, "./Assets/Models/Textures1_alb.png");

	PlaneMesh plane;
	plane.Compile(&core, plane.ReadShader("./StaticMeshVertex.txt"), plane.ReadShader("./TestPixel.txt"));
	//SphereMesh cube;
	//cube.Compile(&core, cube.ReadShader("./StaticMeshVertex.txt"), cube.ReadShader("./StaticMeshPixel.txt"), 10, 20, 1.0f);
	StaticMesh staticMesh;
	staticMesh.Compile(&core, staticMesh.ReadShader("./StaticMeshVertex.txt"), staticMesh.ReadShader("./StaticMeshPixel.txt"), "./Assets/Models/acacia_003.gem", &textureManager);

	ConstantBuffer1 constBufferCPU;
	constBufferCPU.time = 0.0f;
	ConstantBuffer2 constBufferCPU2{};
	constBufferCPU.time = 0.0f;
	float time = 0.0f;

	GamesEngineeringBase::Timer timer;

	while (true)
	{
		dt = timer.dt();
		//constBufferCPU.time += dt;

		constBufferCPU2.time += dt;
		for (int i = 0; i < 4; i++)
		{
			float angle = constBufferCPU2.time + (i * M_PI / 2.0f);
			constBufferCPU2.lights[i] = Vector4(WIDTH / 2.0f + (cosf(angle) * (WIDTH * 0.3f)), HEIGHT / 2.0f + (sinf(angle) * (HEIGHT * 0.3f)), 0, 0);
		}

		time += dt;
		Vector3 from = Vector3(11 * cos(time), 5, 11 * sinf(time));
		view.LookAt(from, to, up);

		Matrix vp = projection * view;

		core.BeginFrame();
		window.ProcessMessages();
		if (window.keys[VK_ESCAPE] == 1)
		{
			break;
		}

		//shader.draw(&core, &constBufferCPU2);
		plane.draw(&core, &vp);
		//cube.draw(&core, &vp);
		staticMesh.draw(&core, &vp, &textureManager);
		core.FinishFrame();
	}

	core.FlushGraphicsQueue();
	return 1;
}