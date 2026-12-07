#pragma once

#include <GLFW/glfw3.h>
#include <bitset>
#include <glm/ext/vector_float2.hpp>

namespace engine::window
{
class Window;
}

namespace engine
{

class Input
{
  public:
    bool down(int key) const;
    bool pressed(int key) const;
    glm::vec2 mouse_delta() const;

  private:
    friend class window::Window;

    void begin_frame();
    void on_key(int key, int action);
    void on_mouse_move(double x, double y);

    std::bitset<GLFW_KEY_LAST + 1> is_down;
    std::bitset<GLFW_KEY_LAST + 1> is_pressed;

    float last_mouse_x = 0.0f;
    float last_mouse_y = 0.0f;
    glm::vec2 delta{0.0f, 0.0f};
};

} // namespace engine
