#include "vbo.hpp"

VBO::VBO(GLint type, bool dynamic)
    : type(type), dynamic(dynamic)
{
    glGenBuffers(1, &this->handle);
}

VBO::~VBO()
{
    this->free();
}

void VBO::free()
{
    glDeleteBuffers(1, &this->handle);
}

void VBO::bind()
{
    glBindBuffer(this->type, this->handle);
}

void VBO::data(void *data, size_t offset, size_t count)
{
    this->bind();
    glBufferData(this->type, count - offset, data, this->dynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);
}
