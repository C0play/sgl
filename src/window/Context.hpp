#pragma once

#include "glad/gl.h"
#include <GLFW/glfw3.h>

#include "exception/Window.hpp"

namespace engine::window
{

class Context
{
  public:
    Context(const Context &) = delete;
    Context &operator=(const Context &) = delete;

    static void init() { static Context instance; }

  private:
    Context()
    {
        if (!glfwInit())
            throw WindowException("Failed to initialize GLFW.");
    }

    ~Context() { glfwTerminate(); }
};
} // namespace engine::window
