#include <fmt/core.h>

#include "renderer.hpp"
#include "global_state.hpp"
#include "window.hpp"

Renderer::Renderer()
{
}

bool Renderer::get_init_error()
{
    return this->_init_error;
}

void Renderer::draw(VAO* vao, VBO* ibo)
{
    vao->bind();
    ibo->bind();
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}
