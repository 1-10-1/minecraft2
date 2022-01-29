#include <fmt/core.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "window.hpp"

#define GLSL_VERSION "#version 330 core"

Window::Window()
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
        window_width, window_height, "MAANCRAPHT", monitor, NULL
    );

    if (!this->handle)
    {
        glfwTerminate();
        fmt::print("Window couldn't be created.\n");
        this->_should_exit = true;
        return;
    };

    glfwMakeContextCurrent(this->handle);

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
    (void)io;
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

    float positions[] = {
        -0.5f, -0.5f,
         0.5f, -0.5f,
         0.5f,  0.5f,
        -0.5f,  0.5f
    };

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    VAO vao;
    vao.bind();

    VBO vbo(GL_ARRAY_BUFFER, GL_FALSE);
    vbo.data(&positions, 0, 4 * 2 * sizeof(float));

    vao.attr(&vbo, 0, 2, GL_FLOAT, sizeof(float) * 2, 0);

    VBO ibo(GL_ELEMENT_ARRAY_BUFFER, GL_FALSE);
    ibo.data(&indices, 0, 6 * sizeof(unsigned int));

    while (!glfwWindowShouldClose(this->handle))
    {
        ImGui_ImplGlfw_NewFrame();

        // TODO: Imgui is set-up. Show fps on the top-right.

        int display_w, display_h;
        glfwGetFramebufferSize(this->handle, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(_clear_color.x, _clear_color.y, _clear_color.z, _clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        this->renderer->draw(&vao, &ibo);

        ImGui::Render();

        glfwSwapBuffers(this->handle);
        glfwPollEvents();
    }
    return 0;
}
