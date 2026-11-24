#include "Window.h"
#include "Core.h"

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow)
{
	Window window;
	window.Create(1024, 768, "Window");
	Core core;
	core.Init(window.hwnd, 1024, 768);

	while (true)
	{
		core.BeginFrame();
		window.ProcessMessages();
		if (window.keys[VK_ESCAPE] == 1)
		{
			break;
		}
		core.FinishFrame();
	}

	core.FlushGraphicsQueue();
	return 1;
}