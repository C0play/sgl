#pragma once

#include "glad/gl.h"
#include <GLFW/glfw3.h>
#include <string>

#include "input/Input.hpp"

namespace engine::window
{
class Window
{
  public:
    Window(int width, int height, std::string title);
    ~Window();

    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;

    bool should_close();
    void swap_buffers();
    void poll_events();

    void set_capture_cursor(bool capture_cursor);
    bool is_cursor_captured();

    float get_aspect();
    int get_width();
    int get_height();
    const Input &input();

    void set_viewport(int width, int height);

  private:
    GLFWwindow *window = nullptr;
    Input input_;

    bool capture_cursor = true;
    int width;
    int height;
};
} // namespace engine::window
