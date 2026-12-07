#pragma once
#define _USE_MATH_DEFINES

#include "Math.h"
#include "Window.h"

#include <cmath>

class Camera
{
public:
	Vector3 position;
	Vector3 to;
	Vector3 up;

	Matrix view;
	Matrix projection;
	Matrix viewProjection;

	float fov;
	float aspectRatio;
	float zNear;
	float zFar;

	int moveSpeed = 5;
	float mouseSensitivity = 0.1f;

	float yaw = 0.0f;
	float pitch = 0.0f;
	int lastMouseX = 0;
	int lastMouseY = 0;
	bool isFirstMouseMovement = true;

	void Init(float _aspectRatio)
	{
		position = Vector3(0.0f, 0.0f, 0.0f);
		to = Vector3(0.0f, 0.0f, 1.0f);
		up = Vector3(0.0f, 1.0f, 0.0f);

		fov = 90.0f;
		aspectRatio = _aspectRatio;
		zNear = 0.001f;
		zFar = 10000.0f;

		projection.Projection(aspectRatio, DegreesToRadians(fov), zNear, zFar);
	}

	void HandleInput(Window& window, float deltaTime)
	{
		if (isFirstMouseMovement)
		{
			lastMouseX = window.GetMouseDeltaX();
			lastMouseY = window.GetMouseDeltaY();
			isFirstMouseMovement = false;
		}

		int deltaX = window.GetMouseDeltaX() - lastMouseX;
		int deltaY = window.GetMouseDeltaY() - lastMouseY;

		lastMouseX = window.GetMouseDeltaX();
		lastMouseY = window.GetMouseDeltaY();

		yaw += lastMouseX * mouseSensitivity;
		pitch -= lastMouseY * mouseSensitivity;

		if (pitch > 90.0f)
		{
			pitch = 90.0f;
		}

		if (pitch <= -90.0f)
		{
			pitch = -90.0f;
		}

		float yawRadians = DegreesToRadians(yaw);
		float pitchRadians = DegreesToRadians(pitch);

		to.x = cosf(pitchRadians) * sinf(yawRadians);
		to.y = sinf(pitchRadians);
		to.z = cosf(pitchRadians) * cosf(yawRadians);

		to = to.Normalized();

		Vector3 right = up.Cross(to).Normalized();

		if (window.keys['W'])
		{
			position += to * (moveSpeed * deltaTime);
		}

		if (window.keys['S'])
		{
			position -= to * (moveSpeed * deltaTime);
		}

		if (window.keys['A'])
		{
			position += right * (moveSpeed * deltaTime);
		}

		if (window.keys['D'])
		{
			position -= right * (moveSpeed * deltaTime);
		}
	}

	void Update(float deltaTime)
	{
		//position = Vector3(11 * cosf(deltaTime), 5, 11 * sinf(deltaTime));
		view.LookAt(position, position + to, up);

		viewProjection = projection * view;
	}

private:
	float DegreesToRadians(float degrees)
	{
		return degrees * (M_PI / 180.0f);
	}
};