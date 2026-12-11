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
#include "Camera.h"
#include "AnimatedMesh.h"
#include "Skybox.h"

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
	window.LockCursor();
	Core core;
	core.Init(window.hwnd, WIDTH, HEIGHT);
	//Shader shader(&core);
	//shader.Compile(&core, shader.ReadShader("./Vertex.txt"), shader.ReadShader("./Fragment.txt"));
	Camera camera;
	camera.Init((float)WIDTH / (float)HEIGHT);

	TextureManager textureManager;
	ShaderManager shaderManager;
	//textureManager.Load(&core, "./Assets/Models/Textures1_alb.png");

	PlaneMesh plane;
	plane.Compile(&core, plane.ReadShader("./StaticMeshVertex.txt"), plane.ReadShader("./TestPixel.txt"));
	//SphereMesh cube;
	//cube.Compile(&core, cube.ReadShader("./StaticMeshVertex.txt"), cube.ReadShader("./StaticMeshPixel.txt"), 10, 20, 1.0f);
	/*StaticMesh staticMesh;
	staticMesh.Compile(&core, "./StaticMeshVertex.txt", "./StaticMeshPixel.txt", "./Assets/Models/TRex.gem", &textureManager, &shaderManager);
	staticMesh.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));*/
	AnimatedMesh tRex;
	tRex.Compile(&core, "./AnimatedMeshVertex.txt", "./StaticMeshPixel.txt", "./Assets/Models/TRex.gem", &textureManager, &shaderManager);
	tRex.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));
	StaticMesh rockMesh;
	rockMesh.Compile(&core, "./StaticMeshVertex.txt", "./UnlitMeshPixel.txt", "./Assets/Models/rock_007.gem", &textureManager, &shaderManager);
	rockMesh.planeWorld.Translate(Vector3(0.0f, 0.0f, 10.0f));
	rockMesh.planeWorld.Scale(Vector3(0.005f, 0.005f, 0.005f));
	StaticMesh containerMesh;
	containerMesh.Compile(&core, "./StaticMeshVertex.txt", "./StaticMeshPixel.txt", "./Assets/Models/Containers.gem", &textureManager, &shaderManager);
	containerMesh.planeWorld.Translate(Vector3(10.0f, 0.0f, -9.0f));
	containerMesh.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));
	StaticMesh treeMesh;
	treeMesh.Compile(&core, "./SineMeshVertex.txt", "./StaticMeshPixel.txt", "./Assets/Models/maple.gem", &textureManager, &shaderManager);
	treeMesh.planeWorld.Translate(Vector3(-10.0f, 0.0f, 8.0f));
	treeMesh.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));
	SkyboxMesh skybox;
	skybox.Compile(&core, "./StaticMeshVertex.txt", "./UnlitMeshPixel.txt", "./Assets/Models/cube.gem", &textureManager, &shaderManager);
	skybox.SetPosition(Vector3(0.0f, 0.0f, 0.0f));
	skybox.SetScale(Vector3(100.0f, 100.0f, 100.0f));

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
		camera.HandleInput(window, dt);
		camera.Update(time);

		if ((tRex.planeWorld.GetTranslation() - camera.position).Length() >= 8.0f)
		{
			tRex.Update(dt, "Run");
		}
		else
		{
			tRex.Update(dt, "Idle");
		}
		treeMesh.Update(dt);

		core.BeginFrame();
		window.ProcessMessages();
		if (window.keys[VK_ESCAPE] == 1)
		{
			break;
		}
		if (window.keys[VK_TAB] == 1)
		{
			window.LockCursor();
		}

		//shader.draw(&core, &constBufferCPU2);
		plane.draw(&core, &camera.viewProjection);
		//cube.draw(&core, &vp);
		tRex.draw(&core, &camera.viewProjection, &textureManager);
		rockMesh.draw(&core, &camera.viewProjection, &textureManager);
		containerMesh.draw(&core, &camera.viewProjection, &textureManager);
		treeMesh.draw(&core, &camera.viewProjection, &textureManager);
		skybox.draw(&core, camera, &textureManager);
		core.FinishFrame();
	}

	core.FlushGraphicsQueue();
	return 1;
}