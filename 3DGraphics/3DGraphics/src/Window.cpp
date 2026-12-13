#include "Window.h"

#define WINDOW_GET_X_LPARAM(lp) ((int)(short)LOWORD(lp))
#define WINDOW_GET_Y_LPARAM(lp) ((int)(short)HIWORD(lp))

Window* window;

LRESULT CALLBACK WinProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_DESTROY:
	{
		PostQuitMessage(0);
		exit(0);
		return 0;
	}
	case WM_CLOSE:
	{
		PostQuitMessage(0);
		exit(0);
		return 0;
	}
	case WM_KEYDOWN:
	{
		window->keys[(unsigned int)wParam] = true;
		return 0;
	}
	case WM_KEYUP:
	{
		window->keys[(unsigned int)wParam] = false;
		return 0;
	}
	case WM_LBUTTONDOWN:
	{
		window->UpdateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
		window->mouseButtons[0] = true;
		return 0;
	}
	case WM_LBUTTONUP:
	{
		window->UpdateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
		window->mouseButtons[0] = false;
		return 0;
	}
	case WM_MOUSEMOVE:
	{
		window->UpdateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
		return 0;
	}
	default:
	{
		return DefWindowProc(hwnd, msg, wParam, lParam);
	}
	}
}

void Window::ProcessMessages()
{
	mouseDeltaX = 0.0f;
	mouseDeltaY = 0.0f;

	UpdateCursorLock();

	MSG msg;
	ZeroMemory(&msg, sizeof(MSG));
	while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

void Window::Create(int winWidth, int winHeight, const std::string winName)
{
	WNDCLASSEX wc;
	hInstance = GetModuleHandle(NULL);
	name = winName;
	wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wc.lpfnWndProc = WinProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = hInstance;
	wc.hIcon = LoadIcon(NULL, IDI_WINLOGO);
	wc.hIconSm = wc.hIcon;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wc.lpszMenuName = NULL;
	std::wstring wName = std::wstring(name.begin(), name.end());
	wc.lpszClassName = wName.c_str();
	wc.cbSize = sizeof(WNDCLASSEX);
	RegisterClassEx(&wc);

	width = winWidth;
	height = winHeight;
	DWORD style = WS_OVERLAPPEDWINDOW | WS_VISIBLE;

	hwnd = CreateWindowEx(WS_EX_APPWINDOW, wName.c_str(), wName.c_str(), style, window_x, window_y, width, height, NULL, NULL, hInstance, this);
	window = this;
}

void Window::LockCursor()
{
	if (!isCursorLocked)
	{
		RECT rect;
		GetClientRect(hwnd, &rect);
		MapWindowPoints(hwnd, NULL, (POINT*)&rect, 2);
		ClipCursor(&rect);
		isCursorLocked = true;

		while (ShowCursor(FALSE) >= 0);
	}
	else
	{
		ClipCursor(NULL);
		isCursorLocked = false;

		while (ShowCursor(TRUE) < 0);
	}
}

void Window::UpdateCursorLock()
{
	if (isCursorLocked)
	{
		POINT cursorPos;
		GetCursorPos(&cursorPos);
		RECT rect;
		GetClientRect(hwnd, &rect);
		MapWindowPoints(hwnd, NULL, (POINT*)&rect, 2);
		if (cursorPos.x < rect.left || cursorPos.x > rect.right || cursorPos.y < rect.top || cursorPos.y > rect.bottom)
		{
			int centerX = (rect.left + rect.right) / 2;
			int centerY = (rect.top + rect.bottom) / 2;
			SetCursorPos(centerX, centerY);
			mouseDeltaX = 0.0f;
			mouseDeltaY = 0.0f;
		}
		else
		{
			int centerX = (rect.left + rect.right) / 2;
			int centerY = (rect.top + rect.bottom) / 2;
			mouseDeltaX = static_cast<float>(cursorPos.x - centerX);
			mouseDeltaY = static_cast<float>(cursorPos.y - centerY);
			SetCursorPos(centerX, centerY);
		}
	}
}