#pragma once

#include <GLFW/glfw3.h>

#include "camera/Camera.hpp"
#include "input/Input.hpp"

namespace engine
{

struct FreeCamConfig {
    float move_speed = 4.0f;
    float sprint_multiplier = 2.5f;
    float turn_speed = 45.0f;        // degrees/s for keyboard turning
    float mouse_sensitivity = 0.07f; // degrees/pixel
    bool fly_along_view = false;

    int key_forward = GLFW_KEY_W;
    int key_backward = GLFW_KEY_S;
    int key_left = GLFW_KEY_A;
    int key_right = GLFW_KEY_D;
    int key_up = GLFW_KEY_SPACE;
    int key_down = GLFW_KEY_LEFT_CONTROL;
    int key_sprint = GLFW_KEY_LEFT_SHIFT;

    int key_turn_left = GLFW_KEY_LEFT;
    int key_turn_right = GLFW_KEY_RIGHT;
    int key_turn_up = GLFW_KEY_UP;
    int key_turn_down = GLFW_KEY_DOWN;
};

class FreeCamController
{
  public:
    explicit FreeCamController(const FreeCamConfig &config = {});

    void update_keyboard(Camera &camera, const Input &input, float dt) const;
    void update_mouse(Camera &camera, const Input &input, float dt) const;

    FreeCamConfig &get_config();
    const FreeCamConfig &get_config() const;

  private:
    FreeCamConfig config;
};

} // namespace engine
