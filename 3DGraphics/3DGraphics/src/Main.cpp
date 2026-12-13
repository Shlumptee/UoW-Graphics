#define _USE_MATH_DEFINES

#include "Window.h"
#include "Math.h"
#include "Colour.h"
#include "Core.h"
#include "PSOManager.h"
#include "Triangle.h"
#include "GamesEngineeringBase.h"
#include "Plane.h"
#include "Cube.h"
#include "Sphere.h"
#include "StaticMesh.h"
#include "Texture.h"
#include "Camera.h"
#include "AnimatedMesh.h"
#include "Skybox.h"

#include <cmath>
#include <sstream>
#include <fstream>

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow)
{
	int WIDTH = 1024;
	int HEIGHT = 768;
	float dt = 0.0f;

	float time = 0.0f;

	GamesEngineeringBase::Timer timer;

	TextureManager textureManager;
	ShaderManager shaderManager;

	// Create window and lock mouse cursor to window
	Window window;
	window.Create(WIDTH, HEIGHT, "Window");
	window.LockCursor();

	// Initialise D3D12 renderer using window
	Core core;
	core.Init(window.hwnd, WIDTH, HEIGHT);

	// Init camera
	Camera camera;
	camera.Init((float)WIDTH / (float)HEIGHT, window);

	// Compile all models and shaders used in scene
	PlaneMesh plane;
	plane.Compile(&core, plane.ReadShader("./src/StaticMeshVertex.txt"), plane.ReadShader("./src/TestPixel.txt"));
	/*StaticMesh staticMesh;
	staticMesh.Compile(&core, "./StaticMeshVertex.txt", "./StaticMeshPixel.txt", "./Assets/Models/TRex.gem", &textureManager, &shaderManager);
	staticMesh.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));*/
	AnimatedMesh tRex;
	tRex.Compile(&core, "./src/AnimatedMeshVertex.txt", "./src/StaticMeshPixel.txt", "./Assets/Models/TRex.gem", &textureManager, &shaderManager);
	tRex.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));
	StaticMesh rockMesh;
	rockMesh.Compile(&core, "./src/StaticMeshVertex.txt", "./src/UnlitMeshPixel.txt", "./Assets/Models/rock_007.gem", &textureManager, &shaderManager);
	rockMesh.planeWorld.Translate(Vector3(0.0f, 0.0f, 10.0f));
	rockMesh.planeWorld.Scale(Vector3(0.005f, 0.005f, 0.005f));
	StaticMesh containerMesh;
	containerMesh.Compile(&core, "./src/StaticMeshVertex.txt", "./src/StaticMeshPixel.txt", "./Assets/Models/Containers.gem", &textureManager, &shaderManager);
	containerMesh.planeWorld.Translate(Vector3(10.0f, 0.0f, -9.0f));
	containerMesh.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));
	StaticMesh treeMesh;
	treeMesh.Compile(&core, "./src/SineMeshVertex.txt", "./src/StaticMeshPixel.txt", "./Assets/Models/maple.gem", &textureManager, &shaderManager);
	/*treeMesh.planeWorld.Translate(Vector3(-10.0f, 0.0f, 8.0f));
	treeMesh.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));*/

	// Loop to create different positions for instanced trees to render at
	std::vector<INSTANCE> treeInstances;
	for (int z = 0; z < 5; z++)
	{
		INSTANCE instance;
		instance.w.Identity();

		instance.w.Scale(Vector3(0.01f, 0.01f, 0.01f));
		instance.w.Translate(Vector3(-10.0f, 0.0f, -10.0f + (z * 5.0f)));

		treeInstances.push_back(instance);
	}
	treeMesh.CompileInstanced(&core, "./src/SineMeshVertexInstanced.txt", &shaderManager, treeInstances);

	SkyboxMesh skybox;

	// TEXTURE WINDING ORDER
	// +Z -Z +X -X +Y -Y
	std::string skyboxTextures[6] = {
		"./Assets/Models/Textures/front.jpg",
		"./Assets/Models/Textures/back.jpg",
		"./Assets/Models/Textures/right.jpg",
		"./Assets/Models/Textures/left.jpg",
		"./Assets/Models/Textures/top.jpg",
		"./Assets/Models/Textures/bottom.jpg"
	};
	skybox.Compile(&core, "./src/SkyboxMeshVertex.txt", "./src/SkyboxMeshPixel.txt", skyboxTextures, &textureManager, &shaderManager);

	while (true)
	{
		dt = timer.dt();

		time += dt;
		camera.HandleInput(window, dt);
		camera.Update(time);

		// Change TRex animation based on how close the player is to the model
		if ((tRex.planeWorld.GetTranslation() - camera.position).Length() >= 8.0f)
		{
			tRex.Update(dt, "Run");
		}
		else
		{
			tRex.Update(dt, "Idle");
		}
		// Update for vertex animation
		treeMesh.Update(dt);

		core.BeginFrame();
		window.ProcessMessages();

		if (window.keys[VK_ESCAPE] == 1)
		{
			break;
		}
		if (window.keys[VK_TAB] == 1)
		{
			window.LockCursor();
		}

		// Draw all models
		plane.draw(&core, &camera.viewProjection);
		tRex.draw(&core, &camera.viewProjection, &textureManager);
		rockMesh.draw(&core, &camera.viewProjection, &textureManager);
		containerMesh.draw(&core, &camera.viewProjection, &textureManager);
		//treeMesh.draw(&core, &camera.viewProjection, &textureManager);
		treeMesh.drawInstanced(&core, &camera.viewProjection);
		skybox.draw(&core, camera, &textureManager);

		core.FinishFrame();
	}

	core.FlushGraphicsQueue();
	return 1;
}