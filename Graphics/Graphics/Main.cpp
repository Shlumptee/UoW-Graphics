#define _USE_MATH_DEFINES

#include "GamesEngineeringBase.h"
#include "Math.h"
#include "Triangle.h"

#include <iostream>

int main()
{
	Vector3 v1(1, 2, 3);
	Vector3 v2(2, 2, 2);
	
	std::cout << v1.Dot(v2) << std::endl;
	std::cout << Dot(v1, v2) << std::endl;

	Matrix m1;
	m1.Translate(v1);
	std::cout << m1.m[3] << ", " << m1.m[7] << ", " << m1.m[11] << std::endl;
	m1.Translate(v2);
	std::cout << m1.m[3] << ", " << m1.m[7] << ", " << m1.m[11] << std::endl;

	bool isRunning = true;
	GamesEngineeringBase::Window window;
	//Triangle* tri = new Triangle(512.0f, 384.0f, 300.0f, 200.0f);

	window.create(1024, 768, "Graphics");

	Triangle tri({ 0.0f, 0.3f, 1.0f, 1.0f }, { 0.3f, -0.3f, 1.0f, 1.0f }, { -0.3f, -0.3f, 1.0f, 1.0f }, window);
	Matrix projection;
	projection.Projection(window.getWidth() / window.getHeight(), 45.0f, 0.001f, 10000.0f);
	Matrix view({ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f });

	while (isRunning)
	{
		window.clear();

		tri.Draw(window, projection, view);

		window.present();
	}

	return 1;
}