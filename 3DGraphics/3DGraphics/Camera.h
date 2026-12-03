#pragma once
#define _USE_MATH_DEFINES

#include "Math.h"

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

	void Init(float _aspectRatio)
	{
		position = Vector3(0.0f, 0.0f, 0.0f);
		to = Vector3(0.0f, 0.0f, 1.0f);
		up = Vector3(0.0f, 1.0f, 0.0f);

		fov = 90.0f;
		aspectRatio = _aspectRatio;
		zNear = 0.001f;
		zFar = 10000.0f;

		projection.Projection(aspectRatio, fov * (M_PI / 180.0f), zNear, zFar);
	}

	void Update(float deltaTime)
	{
		position = Vector3(11 * cosf(deltaTime), 5, 11 * sinf(deltaTime));
		view.LookAt(position, /*position + */ to, up);

		viewProjection = projection * view;
	}
};