#pragma once

#include "glad/gl.h"
#include <GLFW/glfw3.h>
#include <string>
#include <utility>

#include "input/Input.hpp"

namespace engine
{
class Window
{
  public:
    Input input;

    Window(int width, int height, std::string title);
    ~Window();

    void close();

    bool should_close();
    void swap_buffers();
    void poll_events();

    std::pair<double, double> get_cursor_pos();

    void set_viewport(int width, int height);

  private:
    GLFWwindow *window = nullptr;
    bool close_flag = false;
};
} // namespace engine
