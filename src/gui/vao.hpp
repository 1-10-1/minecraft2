#pragma once

#include "glheaders.hpp"
#include "vbo.hpp"

struct VAO
{
    GLuint handle;
    VAO();
    ~VAO();
    void free();
    void bind();
    void attr(
        VBO* vbo, GLuint index, GLint size, GLenum type, GLsizei stride,
        size_t offset
    );
};
