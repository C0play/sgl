#include "Input.hpp"

namespace engine
{

bool Input::down(int key) const
{
    if (key < 0 or key > GLFW_KEY_LAST)
        return false;
    return is_down.test(key);
}

bool Input::pressed(int key) const
{
    if (key < 0 or key > GLFW_KEY_LAST)
        return false;
    return is_pressed.test(key);
}

glm::vec2 Input::mouse_delta() const { return delta; }

void Input::begin_frame()
{
    is_pressed.reset();
    delta = {0.0f, 0.0f};
}

void Input::on_key(int key, int action)
{
    if (key < 0 or key > GLFW_KEY_LAST)
        return;

    if (action == GLFW_PRESS)
    {
        is_down.set(key, true);
        is_pressed.set(key, true);
    }
    else if (action == GLFW_RELEASE)
    {
        is_down.set(key, false);
    }
}

void Input::on_mouse_move(double x, double y)
{
    float fx = static_cast<float>(x);
    float fy = static_cast<float>(y);

    delta.x += fx - last_mouse_x;
    delta.y += fy - last_mouse_y;
    last_mouse_x = fx;
    last_mouse_y = fy;
}

} // namespace engine
