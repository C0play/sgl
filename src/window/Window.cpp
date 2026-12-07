#include "glad/gl.h"
#include <GLFW/glfw3.h>

#include "Context.hpp"
#include "Window.hpp"
#include "exception/Window.hpp"

namespace engine::window
{

Window::Window(int width, int height, std::string title)
{
    engine::window::Context::init();

    this->width = width;
    this->height = height;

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

    set_capture_cursor(true);

    int fb_width, fb_height;
    glfwGetFramebufferSize(window, &fb_width, &fb_height);
    set_viewport(fb_width, fb_height);

    glfwSetWindowUserPointer(window, this);

    glfwSetKeyCallback(window, [](GLFWwindow *win, int key, int, int action, int) {
        auto *self = (Window *)(glfwGetWindowUserPointer(win));
        if (self != nullptr)
            self->input_.on_key(key, action);
    });

    glfwSetCursorPosCallback(window, [](GLFWwindow *win, double x, double y) {
        auto *self = (Window *)(glfwGetWindowUserPointer(win));
        if (self != nullptr)
            self->input_.on_mouse_move(x, y);
    });

    glfwSetFramebufferSizeCallback(window, [](GLFWwindow *win, int fb_width, int fb_height) {
        if (fb_width == 0 || fb_height == 0)
            return;

        auto *self = (Window *)(glfwGetWindowUserPointer(win));
        if (self != nullptr)
            self->set_viewport(fb_width, fb_height);
    });
}

Window::~Window()
{
    if (window != nullptr)
    {
        glfwDestroyWindow(window);
    }
}

bool Window::should_close() { return glfwWindowShouldClose(window); }

void Window::swap_buffers() { glfwSwapBuffers(window); }

void Window::poll_events()
{
    input_.begin_frame();
    glfwPollEvents();
}

void Window::set_capture_cursor(bool capture_cursor)
{
    if (capture_cursor)
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    else
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    this->capture_cursor = capture_cursor;
}

bool Window::is_cursor_captured() { return capture_cursor; }

float Window::get_aspect() { return (float)width / (float)height; }
int Window::get_width() { return width; }
int Window::get_height() { return height; }

const Input &Window::input() { return input_; }

void Window::set_viewport(int width, int height)
{
    glViewport(0, 0, width, height);
    this->width = width;
    this->height = height;
}

} // namespace engine::window
