#pragma once

#include "glad/gl.h"
#include <GLFW/glfw3.h>
#include <string>

#include "input/Input.hpp"

namespace engine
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

    float get_aspect();
    float get_width();
    float get_height();
    const Input &input();

    void set_viewport(int width, int height);

  private:
    GLFWwindow *window = nullptr;
    Input input_;

    float width;
    float height;
};
} // namespace engine
