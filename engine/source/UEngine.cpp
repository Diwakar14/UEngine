#include "UEngine.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include "Application.h"

namespace eng
{
	void keyCallback(GLFWwindow* window, int key, int, int action, int)
	{
		auto& inputManager = eng::Engine::GetInstance().GetInputManager();
		if (action == GLFW_PRESS)
		{
			inputManager.SetKeyPressed(key, true);
		}
		else if (action == GLFW_RELEASE)
		{
			inputManager.SetKeyPressed(key, false);
		}
	}

	Engine& Engine::GetInstance()
	{
		static Engine instance;
		return instance;

	}

	bool Engine::Init(int width, int height)
	{
		if (m_application == nullptr) 
		{
			return false;
		}


		if (!glfwInit())
		{
			return false;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


		m_window = glfwCreateWindow(width, height, "OpenGL", nullptr, nullptr);

		if (m_window == nullptr)
		{
			std::cout << "Error creating the window. " << std::endl;
			glfwDestroyWindow(m_window);
			return false;
		}

		glfwSetKeyCallback(m_window, keyCallback);

		glfwMakeContextCurrent(m_window);

		if (glewInit() != GLEW_OK)
		{
			glfwTerminate();
			std:: cout << "Glew could not be initialized" << std::endl;
			return false;
		}

		return m_application->Init();
	}

	void Engine::Run()
	{
		if (m_application == nullptr)
		{
			return;
		}

		m_lastTimePoint = std::chrono::high_resolution_clock::now();
		while (!glfwWindowShouldClose(m_window) && !m_application->NeedToBeClosed())
		{
			glfwPollEvents();

			auto now = std::chrono::high_resolution_clock::now();
			float deltaTime = std::chrono::duration<float>(now - m_lastTimePoint).count();
			m_lastTimePoint = now;

			m_application->Update(deltaTime);

			m_graphicsAPI.SetClearColor(1.0f, 1.0f, 1.0f, 1.0f);
			m_graphicsAPI.ClearBuffer();
			m_renderQueue.Draw(m_graphicsAPI);

			glfwSwapBuffers(m_window);

		}
	}

	void Engine::Destroy()
	{
		if (m_application) 
		{
			m_application->Destroy();
			m_application.reset();
		}
	}

	void Engine::SetApplication(Application* app)
	{
		m_application.reset(app);
	}

	Application* Engine::GetApplication()
	{
		return m_application.get();
	}

	InputManager& Engine::GetInputManager()
	{
		return m_inputManager;
	}

	GraphicsAPI& Engine::GetGraphicsAPI()
	{
		return m_graphicsAPI;
	}
	RenderQueue& Engine::GetRenderQueue()
	{
		return m_renderQueue;
	}
}
