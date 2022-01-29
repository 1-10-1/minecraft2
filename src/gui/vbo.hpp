#pragma once

#include "glheaders.hpp"

struct VBO
{
    GLuint handle;
    GLint type;
    bool dynamic;

    VBO(GLint type, bool dynamic);
    ~VBO();
    void free();
    void bind();
    void data(void* data, size_t offset, size_t count);
};
