#include "glad/gl.h"
#include <GLFW/glfw3.h>
#include <unordered_map>

#include "Context.hpp"
#include "Window.hpp"
#include "exception/Window.hpp"

namespace engine
{

std::unordered_map<GLFWwindow *, Input *> window_inputs;

Window::Window(int width, int height, std::string title)
{
    engine::Context::init();

    this->width = (float)width;
    this->height = (float)height;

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

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    int fb_width, fb_height;
    glfwGetFramebufferSize(window, &fb_width, &fb_height);
    set_viewport(fb_width, fb_height);

    window_inputs[window] = &input_;

    glfwSetKeyCallback(window, [](GLFWwindow *win, int key, int, int action, int) {
        auto input = window_inputs.find(win);
        if (input != window_inputs.end())
            input->second->on_key(key, action);
    });

    glfwSetCursorPosCallback(window, [](GLFWwindow *win, double x, double y) {
        auto input = window_inputs.find(win);
        if (input != window_inputs.end())
            input->second->on_mouse_move(x, y);
    });
}

Window::~Window()
{
    if (window != nullptr)
    {
        glfwDestroyWindow(window);
        window_inputs.erase(window);
    }
}

bool Window::should_close() { return glfwWindowShouldClose(window); }

void Window::swap_buffers() { glfwSwapBuffers(window); }

void Window::poll_events()
{
    input_.begin_frame();
    glfwPollEvents();
}

float Window::get_aspect() { return width / height; }
float Window::get_width() { return width; }
float Window::get_height() { return height; }

const Input &Window::input() { return input_; }

void Window::set_viewport(int width, int height)
{
    glViewport(0, 0, width, height);
    this->width = (float)width;
    this->height = (float)height;
}

} // namespace engine
