#include "Window.h"
#include "Math.h"
#include "Colour.h"
#include "Core.h"
#include "PSOManager.h"
#include "Triangle.h"
#include "GamesEngineeringBase.h"

#include <sstream>
#include <fstream>

class Shader
{
public:
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;
	PSOManager psos;
	ScreenSpaceTriangle prim;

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

		prim.Init(core);
		psos.createPSO(core, "Triangle", vertexShader, pixelShader, prim.inputLayoutDesc);
	}

	void draw(Core* core)
	{
		core->beginRenderPass();
		psos.bind(core, "Triangle");
		prim.draw(core);
	}
};

struct alignas (16) ConstantBuffer
{
	float time;
};

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow)
{
	Window window;
	window.Create(1024, 768, "Window");
	Core core;
	core.Init(window.hwnd, 1024, 768);
	Shader shader;
	shader.Compile(&core, shader.ReadShader("./Vertex.txt"), shader.ReadShader("./Fragment.txt"));

	ConstantBuffer constBufferCPU;
	constBufferCPU.time = 0;
	GamesEngineeringBase::Timer timer;

	while (true)
	{
		float dt = timer.dt();
		constBufferCPU.time += dt;

		core.BeginFrame();
		window.ProcessMessages();
		if (window.keys[VK_ESCAPE] == 1)
		{
			break;
		}

		shader.draw(&core);
		core.FinishFrame();
	}

	core.FlushGraphicsQueue();
	return 1;
}