#include "Window.h"

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow)
{
	Window window;
	window.Create(1024, 768, "Window");
	while (true)
	{
		window.ProcessMessages();
	}
	return 1;
}