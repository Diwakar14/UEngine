#pragma once
#include <GL/glew.h>
#include <vector>

namespace eng
{
    struct VertexElement
    {
        GLuint index;      // Attribute location in shader (e.g., layout(location = 0))
        GLuint size;       // Number of components (e.g., 3 for position, 4 for color)
        GLuint type;       // Data type (e.g., GL_FLOAT)
        uint32_t offset;   // Byte offset from start of vertex
    };

    struct VertexLayout
    {
        std::vector<VertexElement> elements;
        uint32_t stride = 0; // Total size of a single vertex in bytes
    };
}