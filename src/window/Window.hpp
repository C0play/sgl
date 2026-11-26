#pragma once

#include "../../libs/glad/gl.h"
#include <GLFW/glfw3.h>
#include <string>
#include <utility>



namespace engine
{
class Window
{
  public:
    Window(int width, int height, std::string title);
    ~Window();

    bool should_close();
    void swap_buffers();
    void poll_events();

    std::pair<double, double> get_cursor_pos();

    void set_viewport(int width, int height);

  private:
    GLFWwindow *window = nullptr;
};
} // namespace engine
