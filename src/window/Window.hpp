#pragma once

#include "../../libs/glad/gl.h"
#include <GLFW/glfw3.h>
#include <memory>
#include <string>

#include "../exception/Window.hpp"

namespace engine
{
struct glfwContext
{
    glfwContext()
    {
        if (!glfwInit())
            throw WindowException("Failed to initialize GLFW.");
    }
    ~glfwContext() { glfwTerminate(); }
};

class Window
{
  public:
    Window(int width, int height, std::string title);
    ~Window();

    bool should_close();
    void swap_buffers();
    void poll_events();

  private:
    GLFWwindow *window = nullptr;
    std::shared_ptr<glfwContext> context;

    static std::shared_ptr<glfwContext> make_context();
};
} // namespace engine
