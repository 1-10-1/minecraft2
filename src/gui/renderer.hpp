#pragma once

#include "vao.hpp"

struct Renderer {
	Renderer();
	void draw(VAO* vao, VBO* ibo);

	bool get_init_error();

private:
	bool _init_error = false;
};
