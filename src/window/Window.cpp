#include "glad/gl.h"
#include <GLFW/glfw3.h>
#include <utility>

#include "Context.hpp"
#include "Window.hpp"
#include "exception/Window.hpp"

namespace engine
{

Window::Window(int width, int height, std::string title)
{
    engine::Context::init();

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

Window::~Window()
{
    if (window != nullptr)
        glfwDestroyWindow(window);
}

void Window::close() { close_flag = true; }

bool Window::should_close() { return glfwWindowShouldClose(window) or close_flag; }

void Window::swap_buffers() { glfwSwapBuffers(window); }

void Window::poll_events()
{
    glfwPollEvents();
    for (auto &[key, cb] : input.get_callbacks())
    {
        int state = glfwGetKey(window, key);
        cb(key, state);
    }
}

std::pair<double, double> Window::get_cursor_pos()
{
    double x, y;
    glfwGetCursorPos(window, &x, &y);
    return std::make_pair(x, y);
}

void Window::set_viewport(int width, int height) { glViewport(0, 0, width, height); }

} // namespace engine
