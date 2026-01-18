#pragma once
#include <iostream>
#include "Game.h"
#include "TestObject.h"


bool Game::Init()
{
    m_scene.CreateObject<TestObject>("Obj1");
    return true;
}

void Game::Update(float deltaTime)
{
    m_scene.Update(deltaTime);
}

void Game::Destroy()
{

}
