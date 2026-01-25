#include "TestObject.h"
#include "GL/glew.h"
#include "GLFW/glfw3.h"
#include <iostream>


TestObject::TestObject() 
{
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

    AddComponent(new eng::MeshComponent(material, mesh));

}


void TestObject::Update(float deltaTime)
{
    eng::GameObject::Update(deltaTime);

#if 0
    auto& input = eng::Engine::GetInstance().GetInputManager();
    auto position = GetPosition();
    auto rotation = GetRotation();

    if (input.IsKeyPressed(GLFW_KEY_A))
    {
        std::cout << "A" << std::endl;
        position.x -= 0.001f;
    }
    else if (input.IsKeyPressed(GLFW_KEY_D))
    {
        position.x += 0.001f;
    }

    if (input.IsKeyPressed(GLFW_KEY_W))
    {
        position.y += 0.001f;
    }
    else if (input.IsKeyPressed(GLFW_KEY_S))
    {
        position.y -= 0.001f;
    }

    if (input.IsKeyPressed(GLFW_KEY_SPACE))
    {
        std::cout << "Up" <<std:: endl;
        rotation.z += 0.1f;
    }

    SetPosition(position);
    SetRotation(rotation);
#endif
}