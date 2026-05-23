#include "Game.h"
#include "TestObject.h"
#include "Player.h"

#include <iostream>

bool Game::Init()
{
    auto fs = eng::Engine::GetInstance().GetFileSystem();
    auto texture = eng::Texture::Load("brick.png");

    m_scene = new eng::Scene();
    eng::Engine::GetInstance().SetScene(m_scene);

    auto player = m_scene->CreateObject<Player>("Player");
    player->Init();
    m_scene->SetMainCamera(player);


    m_scene->CreateObject<TestObject>("TestObject");
    auto material = eng::Material::Load("materials/brick.mat");
    auto mesh = eng::Mesh::CreateBox();

    auto objectA = m_scene->CreateObject("ObjectA");
    objectA->AddComponent(new eng::MeshComponent(material, mesh));
    objectA->SetPosition(glm::vec3(0.0f, 1.0f, 0.0f));

    auto objectB = m_scene->CreateObject("ObjectB");
    objectB->AddComponent(new eng::MeshComponent(material, mesh));
    objectB->SetPosition(glm::vec3(0.0f, 2.0f, 2.0f));
    objectB->SetRotation(glm::vec3(0.0f, 2.0f, 0.0f));

    auto objectC = m_scene->CreateObject("ObjectC");
    objectC->AddComponent(new eng::MeshComponent(material, mesh));
    objectC->SetPosition(glm::vec3(-2.0f, 0.0f, 0.0f));
    objectC->SetRotation(glm::vec3(1.0f, 0.0f, 1.0f));
    objectC->SetScale(glm::vec3(1.5f, 1.5f, 1.5f));

    auto gameObject = eng::GameObject::LoadGLTF("models/suzanne/Suzanne.gltf");
    gameObject->SetPosition(glm::vec3(0.0f, 0.0f, -2.0f));

    auto light = m_scene->CreateObject("Light");
    auto lightComponent = new eng::LightComponent();
    lightComponent->SetColor(glm::vec3(1.0f));
    light->AddComponent(lightComponent);
    light->SetPosition(glm::vec3(0.0f, 2.0f, 5.0f));


    auto light2 = m_scene->CreateObject("Light2");
    auto lightComponent2 = new eng::LightComponent();
    lightComponent2->SetColor(glm::vec3(1.0f, .6f, .4f));
    light2->AddComponent(lightComponent2);
    light2->SetPosition(glm::vec3(2.0f, 6.0f, 5.0f));


    auto ground = m_scene->CreateObject("Ground");
    ground->SetPosition(glm::vec3(0.0f, -1.0f, 0.0f));

    glm::vec3 groundExtents(50.0f, 1.0f, 50.0f);
    auto groundMesh = eng::Mesh::CreateBox(groundExtents);
    ground->AddComponent(new eng::MeshComponent(material, groundMesh));

    auto groundCollider = std::make_shared<eng::BoxCollider>(groundExtents);
    auto groundBody = std::make_shared<eng::RigidBody>(
        eng::BodyType::Static, groundCollider, 0.0, 0.5f);
    ground->AddComponent(new eng::PhysicsComponent(groundBody));

    auto boxObj = m_scene->CreateObject("FallingBox");
    boxObj->AddComponent(new eng::MeshComponent(material, mesh));
    boxObj->SetPosition(glm::vec3(0.0f, 20.0f, 2.0f));
    boxObj->SetRotation(glm::quat(glm::vec3(1.0f, 2.0f, 0.0f)));
    auto boxCollider = std::make_shared<eng::BoxCollider>(glm::vec3(1.0f));
    auto boxBody = std::make_shared<eng::RigidBody>(
        eng::BodyType::Dynamic, boxCollider, 1.0f, 1.5f);
    boxObj->AddComponent(new eng::PhysicsComponent(boxBody));

    return true;
}

void Game::Update(float deltaTime)
{
    m_scene->Update(deltaTime);
}

void Game::Destroy()
{

}