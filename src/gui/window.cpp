#include <string>
#include <fstream>

#include <fmt/core.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "fonts/minecraft.hpp"
#include "window.hpp"

#define GLSL_VERSION "#version 330 core"

inline uint64_t && get_current_timespec()
{
    struct timespec ts;
#pragma warning( push )
#pragma warning( disable: 6031 )
    timespec_get(&ts, TIME_UTC);
#pragma warning( pop )
    return (ts.tv_sec * NANOSEC_PER_SEC) + ts.tv_nsec;
}

Window::Window()
    : last_frame(get_current_timespec()), last_second(get_current_timespec())
{
    if (!glfwInit())
    {
        fmt::print(stderr, "Couldn't initialize GLFW.\n");
        this->_should_exit = true;
        return;
    }

    int window_width = WINDOW_WIDTH;
    int window_height = WINDOW_HEIGHT;

    GLFWmonitor* monitor = NULL;

    if (WINDOW_FULLSCREEN)
    {
        int mode_count;
        monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* modes = glfwGetVideoModes(monitor, &mode_count);
        window_width = modes[mode_count - 1].width;
        window_height = modes[mode_count - 1].height;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    this->handle = glfwCreateWindow(
        window_width, window_height, "Minecraft", monitor, NULL
    );

    if (!this->handle)
    {
        glfwTerminate();
        fmt::print("Window couldn't be created.\n");
        this->_should_exit = true;
        return;
    };

    glfwMakeContextCurrent(this->handle);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        fmt::print(stderr, "Error initializing GLAD\n");
        glfwTerminate();
        this->_should_exit = true;
        return;
    }

    this->renderer = new Renderer();
    if (this->renderer->get_init_error())
    {
        this->_should_exit = true;
        return;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();

    {
        ImFontConfig font_cfg;
        font_cfg.OversampleV = 2;
        io.Fonts->AddFontFromMemoryCompressedBase85TTF(minecraft_compressed_data_base85, 32.f, &font_cfg);
    }

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(this->handle, true);
    ImGui_ImplOpenGL3_Init(GLSL_VERSION);
}

Window::~Window()
{
    glfwDestroyWindow(this->handle);
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
}

int Window::loop()
{
    if (this->_should_exit) return 1;

    while (!glfwWindowShouldClose(this->handle))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        this->frames++;

        uint64_t current_timespec = get_current_timespec();
        this->frame_delta = current_timespec - this->last_frame;
        this->last_frame = current_timespec;

        if (current_timespec - this->last_second > NANOSEC_PER_SEC) {
            this->fps = this->frames;
            this->frames = 0;
            this->last_second = current_timespec;
        }

        ImGui::Begin(
            "main",
            NULL,
            ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_NoBackground |
            ImGuiWindowFlags_AlwaysAutoResize |
            ImGuiWindowFlags_NoMove
        );

        ImGui::SetWindowFontScale(2.0);
        ImGui::Text("%d FPS", this->fps);

        ImGui::End();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(this->handle, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(_clear_color.x * _clear_color.w, _clear_color.y * _clear_color.w, _clear_color.z * _clear_color.w, _clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(this->handle);
    }
    return 0;
}
