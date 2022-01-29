#include "vao.hpp"

VAO::VAO()
{
    glGenVertexArrays(1, &this->handle);
}

VAO::~VAO()
{
    this->free();
}

void VAO::free()
{
    glDeleteVertexArrays(1, &this->handle);
}

void VAO::bind()
{
    glBindVertexArray(this->handle);
}

void VAO::attr(VBO* vbo, GLuint index, GLint size, GLenum type,
    GLsizei stride, size_t offset)
{
    this->bind();
    vbo->bind();

    // NOTE: glVertexAttribPointer will AUTO-CONVERT integer values to floating point.
    // Integer vertex attributes must be specified with glVertexAttribIPointer.
    // THIS IS EVIL. OpenGL is bad. Who designed this to fail silently?
    switch (type)
    {
        case GL_BYTE:
        case GL_UNSIGNED_BYTE:
        case GL_SHORT:
        case GL_UNSIGNED_SHORT:
        case GL_INT:
        case GL_UNSIGNED_INT:
        case GL_INT_2_10_10_10_REV:
        case GL_UNSIGNED_INT_2_10_10_10_REV:
            glVertexAttribIPointer(index, size, type, stride, (void *) offset);
            break;
        default:
            glVertexAttribPointer(index, size, type, GL_FALSE, stride, (const void *) offset);
            break;
    }

    glEnableVertexAttribArray(index);
}
