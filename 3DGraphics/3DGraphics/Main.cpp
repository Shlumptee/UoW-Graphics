#include "Window.h"
#include "Math.h"
#include "Colour.h"
#include "Core.h"
#include "PSOManager.h"
#include "Triangle.h"
#include "GamesEngineeringBase.h"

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

struct ConstantBufferVariable
{
	unsigned int offset;
	unsigned int size;
};


class Shader
{
public:
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;
	PSOManager psos;
	ScreenSpaceTriangle prim;
	ConstantBuffer constantBuffer;

	Shader(Core* core)
	{
		constantBuffer.init(core, sizeof(ConstantBuffer2), 2);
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

		prim.Init(core);
		psos.createPSO(core, "Triangle", vertexShader, pixelShader, prim.inputLayoutDesc);
	}

	void draw(Core* core, ConstantBuffer2* cb)
	{
		core->beginRenderPass();
		constantBuffer.update(cb, sizeof(ConstantBuffer2), core->frameIndex());
		core->GetCommandList()->SetGraphicsRootConstantBufferView(1, constantBuffer.getGPUAddress(core->frameIndex()));
		psos.bind(core, "Triangle");
		prim.draw(core);
	}
};

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow)
{
	int WIDTH = 1024;
	int HEIGHT = 768;
	float dt = 0.0f;
	Window window;
	window.Create(WIDTH, HEIGHT, "Window");
	Core core;
	core.Init(window.hwnd, WIDTH, HEIGHT);
	Shader shader(&core);
	shader.Compile(&core, shader.ReadShader("./Vertex.txt"), shader.ReadShader("./Fragment.txt"));

	ConstantBuffer1 constBufferCPU;
	constBufferCPU.time = 0.0f;
	ConstantBuffer2 constBufferCPU2{};
	constBufferCPU.time = 0.0f;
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

		core.BeginFrame();
		window.ProcessMessages();
		if (window.keys[VK_ESCAPE] == 1)
		{
			break;
		}

		shader.draw(&core, &constBufferCPU2);
		core.FinishFrame();
	}

	core.FlushGraphicsQueue();
	return 1;
}