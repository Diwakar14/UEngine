#include <iostream>
#include "graphics/GraphicsAPI.h"
#include "graphics/ShaderProgram.h"
#include "render/Material.h"
#include "render/Mesh.h"

namespace eng
{
    bool GraphicsAPI::Init()
    {
        glEnable(GL_DEPTH_TEST);
        return true;
    }

    const std::shared_ptr<ShaderProgram> &GraphicsAPI::GetDefaultShaderProgram()
    {
        std::string vertexSource = R"(
            #version 330 core
            layout (location = 0) in vec3 position;
            layout (location = 1) in vec3 color;
            layout (location = 2) in vec2 uv;
            layout (location = 3) in vec3 normal;
            layout (location = 4) in vec4 joints;
            layout (location = 5) in vec4 weights;

            out vec2 vUV;
            out vec3 vNormal;
            out vec3 vFragPos;

            uniform mat4 uModel;
            uniform mat4 uView;
            uniform mat4 uProjection;
            uniform mat4 uBones[100];

            void main()
            {
                vUV = uv;

                // Detect if skinned (weights sum > 0)
                float wsum = weights.x + weights.y + weights.z + weights.w;
                vec4 finalPos;
                vec3 finalNormal;

                if (wsum > 0.0)
                {
                    // Normalize weights to avoid skinning artifacts
                    vec4 w = weights;
                    float sumw = w.x + w.y + w.z + w.w;
                    if (sumw > 0.0) w /= sumw;

                    // compute skinned position in *world* space: sum(weights[i] * (uBones[int(joint)] * vec4(position,1)))
                    vec4 skinnedWorld = vec4(0.0);
                    vec3 skinnedNormalWorld = vec3(0.0);

                    for (int i = 0; i < 4; ++i)
                    {
                        int idx = int(joints[i]);
                        idx = clamp(idx, 0, 99);
                        mat4 bm = uBones[idx];
                        float wi = (i == 0) ? w.x : (i == 1) ? w.y : (i == 2) ? w.z : w.w;
                        skinnedWorld += (bm * vec4(position, 1.0)) * wi;
                        skinnedNormalWorld += (mat3(bm) * normal) * wi;
                    }

                    //finalPos = skinnedWorld;
                    finalNormal = normalize(skinnedNormalWorld);
                }
                else
                {
                    finalPos = uModel * vec4(position, 1.0);
                    finalNormal = mat3(transpose(inverse(uModel))) * normal;
                }

                vFragPos = vec3(finalPos);
                vNormal = finalNormal;

                gl_Position = uProjection * uView * finalPos;
            }
        )";

        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        std::string fragmentSource = R"(
            #version 330 core
            out vec4 FragColor;

            struct Light
            {
                vec3 color;
                vec3 position;
            };

            uniform Light uLight;
            uniform vec3 uCameraPos;

            in vec2 vUV;
            in vec3 vNormal;
            in vec3 vFragPos;


            uniform sampler2D baseColorTexture;


            void main()
            {
                vec3 norm = normalize(vNormal);

                // Diffuse
                vec3 lightDirection = normalize(uLight.position - vFragPos);
                float diff = max(dot(norm, lightDirection),0.0);
                vec3 diffuse = diff * uLight.color;

                // Specular
                vec3 viewDir = normalize(uCameraPos - vFragPos);
                vec3 reflectDir = reflect(-lightDirection, norm);
                float spec = pow(max(dot(viewDir, reflectDir), 0.0),32.0);
                float specStrength = 0.5;
                vec3 specular = specStrength * spec * uLight.color;
                vec3 result = diffuse + specular;

                vec4 texColor = texture(baseColorTexture, vUV);
                FragColor = texColor * vec4(result, 1.0);
            }
        )";

        m_defautlShaderProgram = CreateShaderProgram(vertexSource, fragmentSource);

        return m_defautlShaderProgram;
    }

    std::shared_ptr<ShaderProgram> GraphicsAPI::CreateShaderProgram(const std::string &vertexSource, const std::string &fragmentSource)
    {
        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        const char *vertexShaderCStr = vertexSource.c_str();
        glShaderSource(vertexShader, 1, &vertexShaderCStr, nullptr);
        glCompileShader(vertexShader);

        GLint success;
        glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            char infoLog[512];
            glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
            std::cerr << "ERROR:VERTEX_SHADER_COMPILATION_FAILED: " << infoLog << std::endl;
            return nullptr;
        }

        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        const char *fragmentShaderSourceCStr = fragmentSource.c_str();
        glShaderSource(fragmentShader, 1, &fragmentShaderSourceCStr, nullptr);
        glCompileShader(fragmentShader);

        glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            char infoLog[512];
            glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
            std::cerr << "ERROR:FRAGMENT_SHADER_COMPILATION_FAILED: " << infoLog << std::endl;
            return nullptr;
        }

        GLuint shaderProgramID = glCreateProgram();
        glAttachShader(shaderProgramID, vertexShader);
        glAttachShader(shaderProgramID, fragmentShader);
        glLinkProgram(shaderProgramID);

        glGetProgramiv(shaderProgramID, GL_LINK_STATUS, &success);
        if (!success)
        {
            char infoLog[512];
            glGetProgramInfoLog(shaderProgramID, 512, nullptr, infoLog);
            std::cerr << "ERROR:SHADER_PROGRAM_LINKING_FAILED: " << infoLog << std::endl;
            return nullptr;
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        return std::make_shared<ShaderProgram>(shaderProgramID);
    }

    void GraphicsAPI::BindShaderProgram(ShaderProgram *shaderProgram)
    {
        if (shaderProgram != nullptr)
        {
            shaderProgram->Bind();
        }
    }

    void GraphicsAPI::BindMaterial(Material *material)
    {
        if (material != nullptr)
        {
            material->Bind();
        }
    }

    GLuint GraphicsAPI::CreateVertexBuffer(const std::vector<float> &vertices)
    {
        GLuint vbo;
        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        return vbo;
    }

    GLuint GraphicsAPI::CreateIndexBuffer(const std::vector<uint32_t> &indices)
    {
        GLuint ebo;
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
        return ebo;
    }

    void GraphicsAPI::BindMesh(Mesh *mesh)
    {
        if (mesh)
        {
            mesh->Bind();
        }
    }

    void GraphicsAPI::DrawMesh(Mesh *mesh)
    {
        if (mesh)
        {
            mesh->Draw();
        }
    }

    void GraphicsAPI::SetClearColor(float r, float g, float b, float a)
    {
        glClearColor(r, g, b, a);
    }

    void GraphicsAPI::ClearBuffer()
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

}
