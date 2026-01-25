#pragma once
#include <iostream>
#include "Game.h"
#include "TestObject.h"


bool Game::Init()
{
    m_scene = new eng::Scene();
    auto camera = m_scene->CreateObject("Camera");
    camera->AddComponent(new eng::CameraComponent());
    camera->SetPosition(glm::vec3(0.0f, 0.0f, 1.0f));
    camera->AddComponent(new eng::PlayerControllerComponent());

    m_scene->SetMainCamera(camera);
    m_scene->CreateObject<TestObject>("Obj1");


    std::string vertexShaderSource = R"(
    #version 330 core
    layout (location = 0) in vec3 position;
    layout (location = 1) in vec3 color;

    out vec3 vColor;
    uniform mat4 uModel;
    uniform mat4 uView;
    uniform mat4 uProjection;

    void main()
    {
        vColor = color;
        gl_Position = uProjection * uView * uModel * vec4(position, 1.0);
    }
)";

    std::string fragmentShaderSource = R"(
    #version 330 core
    out vec4 FragColor;

    in vec3 vColor;

    void main()
    {
        FragColor = vec4(vColor, 1.0);
    }
)";

    auto& graphicsAPI = eng::Engine::GetInstance().GetGraphicsAPI();
    auto shaderProgram = graphicsAPI.CreateShaderProgram(vertexShaderSource, fragmentShaderSource);
    auto material = std::make_shared<eng::Material>();
    material->SetShaderProgram(shaderProgram);


    std::vector<float> vertices =
    {
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, 0.5f, 0.0f,0.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 1.0f, 0.0f,

        0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 0.0f,0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f
    };

    std::vector<unsigned int> indices =
    {
        0,1,2,
        0,2,3,

        4,5,1,
        4,1,0,

        4,0,3,
        4,3,7,

        1,5,6,
        1,6,2,

        3,2,6,
        3,6,7,

        4,7,6,
        4,6,5

    };

    eng::VertexLayout layout;
    layout.elements.push_back({ 0, 3, GL_FLOAT, 0 }); //Position
    layout.elements.push_back({ 1, 4, GL_FLOAT, sizeof(float) * 3 });
    layout.stride = sizeof(float) * 6;

    auto mesh = std::make_shared<eng::Mesh>(layout, vertices, indices);


    auto objectA = m_scene->CreateObject("objectA");
    objectA->AddComponent(new eng::MeshComponent(material, mesh));
    objectA->SetPosition(glm::vec3(0.0f, 0.0f, 3.0f));


    auto objectB = m_scene->CreateObject("objectB");
    objectB->AddComponent(new eng::MeshComponent(material, mesh));
    objectB->SetPosition(glm::vec3(0.0f, 0.1f, 2.0f));

    auto objectC = m_scene->CreateObject("objectC");
    objectC->AddComponent(new eng::MeshComponent(material, mesh));
    objectC->SetPosition(glm::vec3(0.0f, 1.0f, 3.0f));
    objectC->SetRotation(glm::vec3(0.1f, 0.0f, 0.3f));
    
    eng::Engine::GetInstance().SetScene(m_scene);
    
    return true;
}

void Game::Update(float deltaTime)
{
    m_scene->Update(deltaTime);
}

void Game::Destroy()
{

}
