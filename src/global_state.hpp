#pragma once

#include "gui/glheaders.hpp"
#include "gui/window.hpp"

struct GlobalState {
	Window* window;
};

extern struct GlobalState gState;
