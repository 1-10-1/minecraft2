#pragma once

#include <map>
#include <time.h>
#include <string>
#include <inttypes.h>

#include <imgui.h>

#include "renderer.hpp"
#include "glheaders.hpp"

#define WINDOW_WIDTH 960
#define WINDOW_HEIGHT 540
#define WINDOW_FULLSCREEN false

#define NANOSEC_PER_SEC (1000000000)

inline uint64_t && get_current_timespec();

struct Window
{
	GLFWwindow* handle = nullptr;
	Renderer* renderer = nullptr;

	Window();
	~Window();
	int loop();	
private:
	bool _should_exit = false;
	ImVec4 _clear_color = ImColor(0.5f, 0.5f, 0.5f);
	uint64_t frames = 0,
			 fps = 0,
			 frame_delta = 0,
			 last_frame,
			 last_second;
};
