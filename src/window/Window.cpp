#include "../../libs/glad/gl.h"
#include <GLFW/glfw3.h>

#include "../exception/Window.hpp"
#include "Window.hpp"

engine::Window::Window(int width, int height, std::string title)
{
    context = Window::make_context();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (window == nullptr)
    {
        throw WindowException("Failed to create GLFW window.");
    }

    glfwMakeContextCurrent(window);

    int version = gladLoadGL((GLADloadfunc)glfwGetProcAddress);
    if (version <= 0)
    {
        throw WindowException("Failed to initialize GLAD.");
    }

    glViewport(0, 0, width, height);
}

engine::Window::~Window()
{
    if (window != nullptr)
        glfwDestroyWindow(window);
}

bool engine::Window::should_close() { return glfwWindowShouldClose(window); }
void engine::Window::swap_buffers() { glfwSwapBuffers(window); }
void engine::Window::poll_events() { glfwPollEvents(); }

std::shared_ptr<engine::glfwContext> engine::Window::make_context()
{
    auto new_ref = std::make_shared<glfwContext>();
    return new_ref;
}
