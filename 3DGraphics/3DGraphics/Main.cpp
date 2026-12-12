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

	Window window;
	window.Create(WIDTH, HEIGHT, "Window");
	window.LockCursor();

	Core core;
	core.Init(window.hwnd, WIDTH, HEIGHT);

	Camera camera;
	camera.Init((float)WIDTH / (float)HEIGHT);

	TextureManager textureManager;
	ShaderManager shaderManager;

	PlaneMesh plane;
	plane.Compile(&core, plane.ReadShader("./StaticMeshVertex.txt"), plane.ReadShader("./TestPixel.txt"));
	/*StaticMesh staticMesh;
	staticMesh.Compile(&core, "./StaticMeshVertex.txt", "./StaticMeshPixel.txt", "./Assets/Models/TRex.gem", &textureManager, &shaderManager);
	staticMesh.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));*/
	AnimatedMesh tRex;
	tRex.Compile(&core, "./AnimatedMeshVertex.txt", "./StaticMeshPixel.txt", "./Assets/Models/TRex.gem", &textureManager, &shaderManager);
	tRex.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));
	StaticMesh rockMesh;
	rockMesh.Compile(&core, "./StaticMeshVertex.txt", "./UnlitMeshPixel.txt", "./Assets/Models/rock_007.gem", &textureManager, &shaderManager);
	rockMesh.planeWorld.Translate(Vector3(0.0f, 0.0f, 10.0f));
	rockMesh.planeWorld.Scale(Vector3(0.005f, 0.005f, 0.005f));
	StaticMesh containerMesh;
	containerMesh.Compile(&core, "./StaticMeshVertex.txt", "./StaticMeshPixel.txt", "./Assets/Models/Containers.gem", &textureManager, &shaderManager);
	containerMesh.planeWorld.Translate(Vector3(10.0f, 0.0f, -9.0f));
	containerMesh.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));
	StaticMesh treeMesh;
	treeMesh.Compile(&core, "./SineMeshVertex.txt", "./StaticMeshPixel.txt", "./Assets/Models/maple.gem", &textureManager, &shaderManager);
	/*treeMesh.planeWorld.Translate(Vector3(-10.0f, 0.0f, 8.0f));
	treeMesh.planeWorld.Scale(Vector3(0.01f, 0.01f, 0.01f));*/

	std::vector<INSTANCE> treeInstances;

	for (int z = 0; z < 5; z++)
	{
		INSTANCE instance;
		instance.w.Identity();

		instance.w.Scale(Vector3(0.01f, 0.01f, 0.01f));
		instance.w.Translate(Vector3(-10.0f, 0.0f, -10.0f + (z * 5.0f)));

		treeInstances.push_back(instance);
	}
	treeMesh.CompileInstanced(&core, "./SineMeshVertexInstanced.txt", &shaderManager, treeInstances);

	SkyboxMesh skybox;

	// TEXTURE WINDING ORDER
	// -Z +Z -X +X -Y +Y
	std::string skyboxTextures[6] = {
		"./Assets/Models/Textures/One_alb.png",
		"./Assets/Models/Textures/One_alb.png",
		"./Assets/Models/Textures/One_alb.png",
		"./Assets/Models/Textures/One_alb.png",
		"./Assets/Models/Textures/One_alb.png",
		"./Assets/Models/Textures/One_alb.png"
	};
	skybox.Compile(&core, "./SkyboxMeshVertex.txt", "./SkyboxMeshPixel.txt", skyboxTextures, &textureManager, &shaderManager);

	float time = 0.0f;

	GamesEngineeringBase::Timer timer;

	while (true)
	{
		dt = timer.dt();

		time += dt;
		camera.HandleInput(window, dt);
		camera.Update(time);

		if ((tRex.planeWorld.GetTranslation() - camera.position).Length() >= 8.0f)
		{
			tRex.Update(dt, "Run");
		}
		else
		{
			tRex.Update(dt, "Idle");
		}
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