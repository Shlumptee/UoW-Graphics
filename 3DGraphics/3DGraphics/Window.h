#pragma once

#include <Windows.h>
#include <iostream>

class Window
{
public:
	HWND hwnd;
	HINSTANCE hInstance;
	int width;
	int height;
	int window_x;
	int window_y;
	std::string name;

	bool keys[256];
	int mousex;
	int mousey;
	float mouseDeltaX;
	float mouseDeltaY;
	bool mouseButtons[3];

	Window()
	{
	}

	void Create(int winWidth, int winHeight, const std::string winName);
	void ProcessMessages();

	void UpdateMouse(int x, int y)
	{
		mousex = x;
		mousey = y;
	}

	void LockCursor();
	void UpdateCursorLock();

	float GetMouseDeltaX()
	{
		return mouseDeltaX;
	}
	float GetMouseDeltaY()
	{
		return mouseDeltaY;
	}

private:
	bool isCursorLocked = false;
};