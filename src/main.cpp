#include <fmt/core.h>

#include "global_state.hpp"

GlobalState gState;

int main()
{
    Window window;
    gState.window = &window;
    glfwSetErrorCallback(
        [](int error, const char* description)
        {
            fmt::print(
                stderr,
                "Glfw Error {}: {}\n",
                error,
                description
            );
        }
    );
    return (window.loop() == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
