#pragma once

#include <GLFW/glfw3.h>
#include <functional>
#include <unordered_map>

namespace engine
{

class Input
{
  public:
    Input() {};
    ~Input() {};

    Input &add_keyboard_cb(int key, int action, std::function<void(void)> fn);
    // Input &add_mouse_cb();

    const std::unordered_map<int, std::function<void(int, int)>> &get_callbacks() const;

  private:
    std::unordered_map<int, std::function<void(int, int)>> callbacks;
};

} // namespace engine
