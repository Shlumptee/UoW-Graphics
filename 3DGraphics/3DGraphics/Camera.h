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

	void Init(float _aspectRatio, Window& window)
	{
		// Set initial camera position and orientation
		position = Vector3(0.0f, 0.0f, 0.0f);
		to = Vector3(0.0f, 0.0f, 1.0f);
		up = Vector3(0.0f, 1.0f, 0.0f);

		// Set additional initial camera parameters
		fov = 90.0f;
		aspectRatio = _aspectRatio;
		zNear = 0.001f;
		zFar = 10000.0f;

		// Create the projection matrix using the camera settings
		projection.Projection(aspectRatio, DegreesToRadians(fov), zNear, zFar);

		lastMouseX = window.GetMouseDeltaX();
		lastMouseY = window.GetMouseDeltaY();
	}

	void HandleInput(Window& window, float deltaTime)
	{
		// Get change in mouse position since last frame
		lastMouseX = window.GetMouseDeltaX();
		lastMouseY = window.GetMouseDeltaY();

		// Update horizontal and vertical rotation based on mouse movement
		yaw += lastMouseX * mouseSensitivity;
		pitch -= lastMouseY * mouseSensitivity;

		// Clamp vertical rotation to stop the camera from flipping upside down
		if (pitch > 90.0f)
		{
			pitch = 89.9f;
		}

		if (pitch <= -90.0f)
		{
			pitch = -89.9f;
		}

		// Convert yaw and pitch from degrees to radians
		float yawRadians = DegreesToRadians(yaw);
		float pitchRadians = DegreesToRadians(pitch);

		// Calculate the new forward direction vector based on yaw and pitch
		to.x = cosf(pitchRadians) * sinf(yawRadians);
		to.y = sinf(pitchRadians);
		to.z = cosf(pitchRadians) * cosf(yawRadians);

		to = to.Normalized();

		// Calculate camera's right vector
		Vector3 right = up.Cross(to).Normalized();

		// Check movement keys and update camera position accordingly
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
	// Should probably move this to math.h as it could be useful elsewhere
	float DegreesToRadians(float degrees)
	{
		return degrees * (M_PI / 180.0f);
	}
};