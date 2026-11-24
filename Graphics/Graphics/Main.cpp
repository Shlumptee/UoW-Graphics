#define _USE_MATH_DEFINES

#include "GamesEngineeringBase.h"
#include "GEMLoader.h"
#include "Math.h"
#include "Triangle.h"

#include <iostream>

int main()
{
	bool isRunning = true;
	GamesEngineeringBase::Window window;
	GamesEngineeringBase::Timer timer;
	//Triangle* tri = new Triangle(512.0f, 384.0f, 300.0f, 200.0f);

	window.create(1024, 768, "Graphics");

	Triangle tri({ 0.0f, 0.3f, 1.0f, 1.0f }, { 0.3f, -0.3f, 1.0f, 1.0f }, { -0.3f, -0.3f, 1.0f, 1.0f }, window);
	Matrix projection;
	projection.Projection((float)window.getWidth() / (float)window.getHeight(), 45.0f * (M_PI / 180.0f), 0.001f, 10000.0f);

	Vector3 from(0.0f, 0.0f, 0.0f);
	Vector3 to(0.0f, 0.0f, 0.0f);
	Vector3 up(0.0f, 1.0f, 0.0f);
	Matrix view(from, to, up);

	std::vector<GEMLoader::GEMMesh> meshes;
	GEMLoader::GEMModelLoader loader;

	loader.load("./Assets/Models/Bunny.gem", meshes);
	std::vector<Vector4> vertexList;
	for (int i = 0; i < meshes.size(); i++)
	{
		for (int j = 0; j < meshes[i].indices.size(); j++)
		{
			GEMLoader::GEMVec3 vec;
			int index = meshes[i].indices[j];
			vec = meshes[i].verticesStatic[index].position;
			vertexList.push_back(Vector4(vec.x, vec.y, vec.z, 1.0f));
		}
	}

	float deltaTime = 0.0f;
	float cameraAngle = 0.0f;
	float cameraSpeed = 1.0f;
	float cameraRadius = 0.5f;
	Vector3 target(0.0f, 0.0f, 0.0f);

	std::vector<float> depthBuffer(window.getWidth() * window.getHeight(), 1.0f);

	while (isRunning)
	{
		window.clear();

		deltaTime = timer.dt();

		cameraAngle += cameraSpeed * deltaTime;

		from = Vector3(target.x + cameraRadius * cos(cameraAngle), target.y + 0.5f, target.z + cameraRadius * sinf(cameraAngle));
		view.LookAt(from, to, up);

		for (int i = 0; i < depthBuffer.size(); i++)
		{
			depthBuffer[i] = 1.0f;
		}

		//tri.Draw(window, projection, view);
		for (int i = 0; i < vertexList.size(); i++)
		{
			Triangle tri(vertexList[i], vertexList[i + 1], vertexList[i + 2], window);
			tri.Draw(window, projection, view, depthBuffer);
			i += 2;
		}

		window.present();
	}

	return 1;
}