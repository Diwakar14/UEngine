#pragma once
#include <GL/glew.h>
#include <vector>

namespace eng
{
    struct VertexElement
    {
        GLuint index;    // Attribute location in shader (e.g., layout(location = 0))
        GLuint size;     // Number of components (e.g., 3 for position, 4 for color)
        GLuint type;     // Data type (e.g., GL_FLOAT)
        uint32_t offset; // Byte offset from start of vertex

        static constexpr int PositionIndex = 0;
        static constexpr int ColorIndex = 1;
        static constexpr int UVIndex = 2;
        static constexpr int NormalIndex = 3;
        static constexpr int JointsIndex = 4;
        static constexpr int WeightsIndex = 5;
    };

    struct VertexLayout
    {
        std::vector<VertexElement> elements;
        uint32_t stride = 0; // Total size of a single vertex in bytes
    };
}