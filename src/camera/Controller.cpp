#include "Controller.hpp"

#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

namespace engine::camera::controller
{

Controller::Controller(const Config &config) : config(config) {}

void Controller::update_keyboard(Camera &camera, const Input &input, float dt) const
{
    float speed = config.move_speed;
    if (input.down(config.key_sprint))
        speed *= config.sprint_multiplier;

    const float move = speed * dt;
    const float turn = glm::radians(config.turn_speed) * dt;

    if (input.down(config.key_turn_left))
        camera.rotate(0.0f, turn);
    if (input.down(config.key_turn_right))
        camera.rotate(0.0f, -turn);
    if (input.down(config.key_turn_up))
        camera.rotate(turn, 0.0f);
    if (input.down(config.key_turn_down))
        camera.rotate(-turn, 0.0f);

    const glm::vec3 right = camera.get_right();
    const glm::vec3 forward = config.fly_along_view
                                  ? camera.get_forward()
                                  : glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), right);

    glm::vec3 dir(0.0f);
    if (input.down(config.key_forward))
        dir += forward;
    if (input.down(config.key_backward))
        dir -= forward;
    if (input.down(config.key_right))
        dir += right;
    if (input.down(config.key_left))
        dir -= right;
    if (input.down(config.key_up))
        dir.y += 1.0f;
    if (input.down(config.key_down))
        dir.y -= 1.0f;

    if (glm::dot(dir, dir) > 0.0f)
        camera.move(glm::normalize(dir) * move);
}

void Controller::update_mouse(Camera &camera, const Input &input, float dt) const
{
    const glm::vec2 mouse_delta = input.mouse_delta();
    const float sens = glm::radians(config.mouse_sensitivity);
    camera.rotate(-mouse_delta.y * sens, -mouse_delta.x * sens);
}

Config &Controller::get_config() { return config; }

const Config &Controller::get_config() const { return config; }

} // namespace engine::camera::controller
